const KEYS = { Escape: 0xff1b, ArrowLeft: 0xff51, ArrowUp: 0xff52, ArrowRight: 0xff53, ArrowDown: 0xff54 };

class Paused extends Error {}
class Finished extends Error {}

export function keyCode(name) {
  return KEYS[name] ?? (name.length === 1 ? name.toLowerCase().charCodeAt(0) : 0);
}

export async function loadGame({ wasm, files, args, screen, print = () => {}, now = () => performance.now() }) {
  const opened = [];
  const encoder = new TextEncoder();
  const decoder = new TextDecoder();
  const argv = args.map(arg => encoder.encode(arg + '\0'));
  const output = new TextDecoder();
  let exports, over = false;

  const bytes = (at, size) => new Uint8Array(exports.memory.buffer, at, size);
  const view = () => new DataView(exports.memory.buffer);
  const text = at => {
    const rest = bytes(at);
    return decoder.decode(rest.subarray(0, rest.indexOf(0)));
  };

  const web = {
    window: (width, height, title) => screen.resize(width, height, text(title)),
    clear: () => {},
    draw: (at, width, height, x, y) =>
      screen.draw(new Uint8ClampedArray(exports.memory.buffer, at, width * height * 4), width, height, x, y),
    run: () => { throw new Paused(); },
    stop: () => { over = true; },
    open: path => {
      const data = files[text(path).replace(/^\.\//, '')];
      return data ? opened.push({ data, at: 0 }) - 1 : -1;
    },
    read: (fd, at, size) => {
      const file = opened[fd];
      const part = file.data.subarray(file.at, file.at + size);
      bytes(at, part.length).set(part);
      file.at += part.length;
      return part.length;
    },
  };

  const wasi = {
    args_sizes_get: (count, size) => {
      view().setUint32(count, argv.length, true);
      view().setUint32(size, argv.reduce((sum, arg) => sum + arg.length, 0), true);
      return 0;
    },
    args_get: (pointers, at) => {
      argv.forEach((arg, i) => {
        view().setUint32(pointers + 4 * i, at, true);
        bytes(at, arg.length).set(arg);
        at += arg.length;
      });
      return 0;
    },
    clock_time_get: (id, precision, at) => {
      view().setBigUint64(at, BigInt(Math.round((now() + 1000) * 1e6)), true);
      return 0;
    },
    fd_write: (fd, vectors, count, written) => {
      let size = 0;
      for (let i = 0; i < count; i++) {
        const at = view().getUint32(vectors + 8 * i, true), length = view().getUint32(vectors + 8 * i + 4, true);
        print(output.decode(bytes(at, length), { stream: true }));
        size += length;
      }
      view().setUint32(written, size, true);
      return 0;
    },
    proc_exit: () => { throw new Finished(); },
  };
  const unsupported = () => 52;
  const imports = { web, wasi_snapshot_preview1: new Proxy(wasi, { get: (known, name) => known[name] ?? unsupported }) };

  const module = await WebAssembly.instantiate(wasm, imports);
  exports = module.instance.exports;

  const step = call => {
    if (over) return false;
    try {
      call();
    } catch (error) {
      if (error instanceof Finished) over = true;
      else if (!(error instanceof Paused)) throw error;
    }
    return !over;
  };
  step(() => exports._start());

  return {
    frame: () => step(() => exports.web_frame()),
    key: (pressed, code) => step(() => exports.web_key(pressed ? 1 : 0, code)),
  };
}
