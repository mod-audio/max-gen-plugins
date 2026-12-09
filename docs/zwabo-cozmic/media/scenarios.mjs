// Local scenario for COZMIC (zwabo), written on Paulo Moura Silva's method (tools/media at 212147e).
// COZMIC uses MOD UI's standard film-strip knobs, which the preview does not turn: knob() sets the frame of the strip
// with the same math as MOD UI's film widget (modgui.js: getAndSetSize, stepsFromValue, setRotation).

const around = (selector, margin = 14) =>
  `(() => { const r = document.querySelector('${selector}').getBoundingClientRect();
    return { x: r.left - ${margin}, y: r.top - ${margin}, width: r.width + ${margin * 2}, height: r.height + ${margin * 2} }; })()`;

// Ranges from custom-ttl/zwabo-cozmic/zwabo-cozmic_dsp.ttl
const PORTS = {
  mix: [0, 1], time: [100, 10000], feedback: [0, 1], crossfeed: [0, 1], Filter: [-100, 100], double: [0, 1],
  speed: { points: [0.5, 1, 2] },
};
// The preset SIMPLE 2500 ms of zwabo's V.2 (the panel knobs)
const START = { mix: 1, time: 2500, feedback: 1, crossfeed: 0, speed: 1, Filter: 0, double: 0 };

const knobSetup = `window.__knob = async (symbol, value, ports) => {
  const el = document.querySelector('.mod-knob-image[mod-port-symbol="' + symbol + '"]');
  if (!el.__film) {
    const url = getComputedStyle(el).backgroundImage.match(/url\\(["']?([^"')]+)/)[1];
    const img = new Image(); img.src = url; await img.decode();
    const sw = Math.round(parseFloat(getComputedStyle(el).width));
    const height = parseInt((getComputedStyle(el).backgroundSize.split(' ')[1]) || 0) || img.naturalHeight;
    el.__film = { steps: Math.max(1, Math.round(height * img.naturalWidth / (sw * img.naturalHeight)) - 1), size: sw };
  }
  const p = ports[symbol];
  let fraction;
  if (p.points) { let i = 0; while (i < p.points.length - 1 && value >= p.points[i] + (p.points[i + 1] - p.points[i]) / 2) i++; fraction = i / (p.points.length - 1); }
  else fraction = (value - p[0]) / (p[1] - p[0]);
  const rotation = Math.min(el.__film.steps, Math.max(0, Math.round(fraction * el.__film.steps)));
  el.style.backgroundPosition = (rotation * -el.__film.size) + 'px 0px';
};`;

const setKnob = (ctx, symbol, value) => ctx.eval(`window.__knob(${JSON.stringify(symbol)}, ${value}, ${JSON.stringify(PORTS)})`);

// The finger presses the knob and drags it, as on MOD UI (up turns it up), while the knob follows
async function turn(ctx, symbol, from, to, ms = 1400) {
  const sel = `.mod-knob-image[mod-port-symbol="${symbol}"]`;
  const { x, y } = await ctx.eval(`(() => { const r = document.querySelector('${sel}').getBoundingClientRect(); return { x: r.left + r.width / 2, y: r.top + r.height / 2 }; })()`);
  const finger = (fx, fy, down) => ctx.eval(`(() => { const f = document.getElementById('__finger'); f.style.left = '${fx}px'; f.style.top = '${fy}px'; f.classList.add('shown'); f.classList.toggle('down', ${down}); })()`);
  await finger(x, y, false);
  await ctx.sleep(380);
  await finger(x, y, true);
  await ctx.sleep(120);
  const steps = 24, travel = to > from ? -36 : 36;
  for (let i = 1; i <= steps; i++) {
    await setKnob(ctx, symbol, from + (to - from) * i / steps);
    await finger(x, y + travel * i / steps, true);
    await ctx.sleep(ms / steps);
  }
  await ctx.eval(`document.getElementById('__finger').classList.remove('down')`);
  await ctx.sleep(180);
}

export const scenarios = {
  'zwabo-cozmic': {
    quickstart: {
      viewport: { width: 900, height: 700 },
      query: 'view=shot&latency=150&jacks=1&controls=mix,time,feedback,crossfeed,speed,Filter,double',
      background: '#14161d',
      // the shot view puts the icon at 20,20; this holds the pedal (about 396 x 514) and the jacks on both sides
      clip: '({ x: 0, y: 6, width: 516, height: 548 })',
      async prepare(ctx) {
        await ctx.eval(knobSetup);
        for (const [symbol, value] of Object.entries(START)) await setKnob(ctx, symbol, value);
      },
      async run(ctx) {
        await ctx.sleep(900);
        await turn(ctx, 'double', 0, 1);          // step 4: Double up brings in delay lines 3 and 4
        await ctx.sleep(900);
        await turn(ctx, 'time', 2500, 4000, 900); // as the preset DOUBLE 4000 ms
        await ctx.sleep(1400);
        await turn(ctx, 'time', 4000, 2500, 900); // back to SIMPLE 2500 ms, so the loop is seamless
        await ctx.sleep(300);
        await turn(ctx, 'double', 1, 0);
        await ctx.eval(`document.getElementById('__finger').classList.remove('shown')`);
        await ctx.sleep(600);
      },
      hold: 900,
    },
  },
};
