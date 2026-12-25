import { keyCode, loadGame } from './mlx.js';

const stage = document.querySelector('#stage');
const canvas = stage.querySelector('canvas');
const over = stage.querySelector('#over');
const picker = document.querySelector('#map');
const brush = canvas.getContext('2d', { alpha: false });
const held = new Set();
const { program, start, files } = await (await fetch('files.json')).json();

const bytes = async name => new Uint8Array(await (await fetch(name)).arrayBuffer());
const wasm = await bytes(`${program}.wasm`);
const data = Object.fromEntries(await Promise.all(files.map(async name => [name, await bytes(name)])));

const screen = {
  resize(width, height) {
    canvas.width = width;
    canvas.height = height;
    stage.style.setProperty('--ratio', width / height);
  },
  draw(pixels, width, height, x, y) {
    brush.putImageData(new ImageData(pixels, width, height), x, y);
  },
};

let game, next, said;

async function play() {
  cancelAnimationFrame(next);
  held.clear();
  said = '';
  over.hidden = true;
  stage.dispatchEvent(new CustomEvent('map', { detail: new TextDecoder().decode(data[picker.value]) }));
  const print = text => {
    said += text;
    if (text.endsWith('\n')) stage.dispatchEvent(new CustomEvent('said', { detail: said }));
  };
  game = await loadGame({ wasm, files: data, args: [program, picker.value], screen, print });
  canvas.focus({ preventScroll: true });
  tick();
}

function tick() {
  if (!game.frame()) return finish();
  next = requestAnimationFrame(tick);
}

function finish() {
  cancelAnimationFrame(next);
  over.querySelector('p').textContent = said.replace(/\x1b\[[\d;]*m/g, '').trim().split('\n').slice(-4).join('\n') || 'The game closed.';
  over.hidden = false;
  over.querySelector('button').focus();
}

function press(name, pressed) {
  const code = keyCode(name);
  if (!code || held.has(code) === pressed) return;
  pressed ? held.add(code) : held.delete(code);
  if (game && !game.key(pressed, code)) finish();
}

// Holding a key on Linux sends release and press again and again, and the games count on it.
function again(name) {
  press(name, false);
  press(name, true);
}

function releaseAll() {
  for (const code of [...held]) {
    held.delete(code);
    game?.key(false, code);
  }
}

addEventListener('keydown', event => {
  if (event.ctrlKey || event.metaKey || event.altKey || !over.hidden) return;
  if (event.target.closest('select, a') || (event.key === 'Enter' && event.target.closest('button'))) return;
  if (event.key.startsWith('Arrow')) event.preventDefault();
  event.repeat ? again(event.key) : press(event.key, true);
});
addEventListener('keyup', event => press(event.key, false));
addEventListener('blur', releaseAll);

for (const button of document.querySelectorAll('[data-key]')) {
  const key = button.dataset.key;
  let timer;
  button.addEventListener('pointerdown', event => {
    event.preventDefault();
    button.setPointerCapture(event.pointerId);
    press(key, true);
    timer = setInterval(again, 140, key);
  });
  button.addEventListener('lostpointercapture', () => {
    clearInterval(timer);
    press(key, false);
  });
  button.addEventListener('contextmenu', event => event.preventDefault());
}

// index.html has names for the maps it knows. Every other map is listed under its file name.
for (const name of files.filter(name => name.startsWith('maps/') && !picker.querySelector(`[value="${name}"]`))) {
  picker.add(new Option(name.slice(5).replace(/\.\w+$/, ''), name));
}
picker.value = start;
picker.addEventListener('change', play);
over.querySelector('button').addEventListener('click', play);
await play();
document.documentElement.dataset.ready = '';
