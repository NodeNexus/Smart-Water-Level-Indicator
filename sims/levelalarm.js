// waterlevel.ino: alarm from 90%, cleared under 85%, one minute of beeps, then only the LED.
const ALARM_PCT = 90, CLEAR_PCT = 85, BEEP_FOR_MS = 60000;

export default {
  speed: 4,
  note: 'Time runs 4 times faster here, so the beeping stops after 15 seconds.',
  controls: [
    { type: 'range', id: 'water', label: 'Water in the tank', min: 0, max: 100, value: 62, unit: '%' },
    { type: 'switch', id: 'sensor', label: 'Level sensor connected', value: true },
  ],
  create: () => ({ level: NaN, misses: 0, alarm: false, since: 0, buzzer: false, led: false, next: 0, nextLine: 0, log: [] }),
  step(s, c, dt, now) {
    if (now >= s.next) {
      s.next = now + 500;
      if (c.sensor) { s.misses = 0; s.level = Number.isNaN(s.level) ? c.water : s.level + (c.water - s.level) * 0.5; }
      else if (++s.misses >= 3) { s.misses = 3; s.level = NaN; }
      if (!s.alarm && s.level >= ALARM_PCT) { s.alarm = true; s.since = now; }
      else if (s.alarm && !(s.level >= CLEAR_PCT)) s.alarm = false;
      if (now >= s.nextLine) {
        s.nextLine = now + 4000; // the board prints twice a second, which is too fast to read here
        s.log.push(Number.isNaN(s.level) ? 'No echo. Check the sensor.' : `${s.level.toFixed(0)} % full${s.alarm ? ', ALARM' : ''}`);
      }
    }
    s.buzzer = s.alarm && now - s.since < BEEP_FOR_MS && now % 1000 < 200;
    s.led = s.alarm || (Number.isNaN(s.level) && now % 2000 < 100);
  },
  outputs: (s) => [['Buzzer', s.buzzer], ['LED', s.led, '#c8553d']],
  mount(stage, { serial, el }, s, c) {
    const water = el('i'), tank = el('div', { className: 'tank', role: 'img' }, el('b', {}, '90%'), water);
    stage.append(tank);
    const print = serial(stage);
    return () => {
      water.style.height = `${c.water}%`;
      tank.setAttribute('aria-label', `Tank, ${c.water} percent full`);
      while (s.log.length) print(s.log.shift());
    };
  },
};
