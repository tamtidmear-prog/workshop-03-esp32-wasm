// capture-video.js — drive the WASM sim with puppeteer, screenshot frame-by-frame.
// Frames go to $FRAMES; ffmpeg (see serve-capture-video.sh) stitches them to mp4.
// Requires puppeteer-core + a Chrome at $CHROME. swiftshader flags keep the
// WebGL/SDL canvas from rendering black in headless.
const puppeteer = require(process.env.PPTR || 'puppeteer-core');
const fs = require('fs');

const URL    = process.env.URL    || 'http://localhost:8108/vialumen_sim.html';
const FRAMES = process.env.FRAMES || '/tmp/vlframes';
const N      = parseInt(process.env.N || '48', 10);
const DELAY  = parseInt(process.env.DELAY || '110', 10);

(async () => {
  fs.rmSync(FRAMES, { recursive: true, force: true });
  fs.mkdirSync(FRAMES, { recursive: true });

  const browser = await puppeteer.launch({
    executablePath: process.env.CHROME,
    headless: 'new',
    args: [
      '--no-sandbox', '--disable-gpu', '--hide-scrollbars',
      '--enable-unsafe-swiftshader', '--use-angle=swiftshader',
    ],
  });
  const page = await browser.newPage();
  await page.setViewport({ width: 480, height: 340, deviceScaleFactor: 1 });
  await page.goto(URL, { waitUntil: 'load' });
  await new Promise((r) => setTimeout(r, 2500)); // wasm instantiate + first paint

  for (let i = 0; i < N; i++) {
    await page.screenshot({ path: `${FRAMES}/f${String(i).padStart(3, '0')}.png` });
    await new Promise((r) => setTimeout(r, DELAY));
  }
  await browser.close();
  console.log(`captured ${N} frames -> ${FRAMES}`);
})().catch((e) => { console.error(e); process.exit(1); });
