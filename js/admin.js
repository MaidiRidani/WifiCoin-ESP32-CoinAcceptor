
/* ============================================================
   WifiCoin Monitoring Dashboard — mock data & interactions
   ============================================================ */

/* ---------- Icon library (inline SVG paths) ---------- */
const ICONS = {
  users: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M17 21v-2a4 4 0 0 0-4-4H5a4 4 0 0 0-4 4v2"/><circle cx="9" cy="7" r="4"/><path d="M23 21v-2a4 4 0 0 0-3-3.87"/><path d="M16 3.13a4 4 0 0 1 0 7.75"/></svg>',
  userCheck: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M16 21v-2a4 4 0 0 0-4-4H6a4 4 0 0 0-4 4v2"/><circle cx="9" cy="7" r="4"/><polyline points="17 11 19 13 23 9"/></svg>',
  userClock: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M13 21v-2a4 4 0 0 0-4-4H5a4 4 0 0 0-4 4v2"/><circle cx="7" cy="7" r="4"/><circle cx="18" cy="15" r="5"/><path d="M18 13.5V15l1 1"/></svg>',
  userX: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M16 21v-2a4 4 0 0 0-4-4H6a4 4 0 0 0-4 4v2"/><circle cx="9" cy="7" r="4"/><line x1="17" y1="8" x2="22" y2="13"/><line x1="22" y1="8" x2="17" y2="13"/></svg>',
  coins: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><ellipse cx="12" cy="5" rx="9" ry="3"/><path d="M21 12c0 1.66-4 3-9 3s-9-1.34-9-3"/><path d="M3 5v14c0 1.66 4 3 9 3s9-1.34 9-3V5"/></svg>',
  clock: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><polyline points="12 6 12 12 16 14"/></svg>',
  receipt: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M4 2v20l2-1 2 1 2-1 2 1 2-1 2 1 2-1 2 1V2l-2 1-2-1-2 1-2-1-2 1-2-1-2 1Z"/><path d="M8 7h8"/><path d="M8 11h8"/><path d="M8 15h5"/></svg>',
  trending: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polyline points="23 6 13.5 15.5 8.5 10.5 1 18"/><polyline points="17 6 23 6 23 12"/></svg>',
  eye: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/></svg>',
  cpu: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="4" y="4" width="16" height="16" rx="2"/><rect x="9" y="9" width="6" height="6"/><path d="M9 1v3M15 1v3M9 20v3M15 20v3M20 9h3M20 14h3M1 9h3M1 14h3"/></svg>',
  wifi: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12.55a11 11 0 0 1 14.08 0"/><path d="M1.42 9a16 16 0 0 1 21.16 0"/><path d="M8.53 16.11a6 6 0 0 1 6.95 0"/><line x1="12" y1="20" x2="12.01" y2="20"/></svg>',
  coinAcceptor: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M12 7v10M9.5 9.5h4a1.5 1.5 0 0 1 0 3h-3a1.5 1.5 0 0 0 0 3h4"/></svg>',
  help: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><path d="M9.09 9a3 3 0 0 1 5.83 1c0 2-3 3-3 3"/><line x1="12" y1="17" x2="12.01" y2="17"/></svg>',
  idCard: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="2" y="4" width="20" height="16" rx="2"/><circle cx="9" cy="10" r="2"/><path d="M6 16a3 3 0 0 1 6 0"/><line x1="15" y1="9" x2="19" y2="9"/><line x1="15" y1="13" x2="19" y2="13"/></svg>',
  calendar: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="18" rx="2"/><line x1="16" y1="2" x2="16" y2="6"/><line x1="8" y1="2" x2="8" y2="6"/><line x1="3" y1="10" x2="21" y2="10"/></svg>',
  activity: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polyline points="22 12 18 12 15 21 9 3 6 12 2 12"/></svg>',
  award: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="8" r="7"/><polyline points="8.21 13.89 7 23 12 20 17 23 15.79 13.88"/></svg>',
  target: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="10"/><circle cx="12" cy="12" r="6"/><circle cx="12" cy="12" r="2"/></svg>'
};

/* ---------- Formatting helpers ---------- */
const rp = (n) => 'Rp ' + n.toLocaleString('id-ID');
const nf = (n) => n.toLocaleString('id-ID');

/* ============ STAT CARDS ============ */
const STATS = [
{ label: 'Total User', value: '128', desc: 'All registered users', icon: 'users', color: 'blue' },
{ label: 'User Active', value: '12', desc: 'Internet currently active', icon: 'userCheck', color: 'green' },
{ label: 'User Ready', value: '23', desc: 'Ready to use', icon: 'userClock', color: 'yellow' },
{ label: 'User Expired', value: '93', desc: 'Session expired', icon: 'userX', color: 'red' },
{ label: 'Total Coin', value: rp(1850000), desc: 'Total coin received', icon: 'coins', color: 'purple' },
{ label: 'Total Minutes', value: nf(18250), desc: 'Total minutes provided', icon: 'clock', color: 'blue' },
{ label: 'Total Transactions', value: '356', desc: 'Total coin transactions', icon: 'receipt', color: 'cyan' },
{ label: 'Average per User', value: rp(14453), desc: 'Average coin per user', icon: 'trending', color: 'yellow' }];


function renderStats() {
  document.getElementById('statGrid').innerHTML = STATS.map((s) => `
    <div class="stat-card">
      <div class="stat-card__top">
        <div class="stat-card__icon ic-${s.color}">${ICONS[s.icon]}</div>
        <span class="stat-card__label">${s.label}</span>
      </div>
      <div class="stat-card__value">${s.value}</div>
      <div class="stat-card__desc">${s.desc}</div>
    </div>`).join('');
}

/* ============ MACHINE STATUS ============ */
const MACHINES = [
{ name: 'ESP32', sub: 'Connection with ESP32', icon: 'cpu', color: 'green', pill: 'ONLINE', pillClass: 'online' },
{ name: 'WebSocket', sub: 'WebSocket Server', icon: 'wifi', color: 'green', pill: 'CONNECTED', pillClass: 'connected' },
{ name: 'Coin Acceptor', sub: 'Coin Acceptor Device', icon: 'coinAcceptor', color: 'yellow', pill: 'UNKNOWN', pillClass: 'unknown', help: true, note: 'Heartbeat not available in this version' },
{ name: 'Hotspot (Local)', sub: 'Local Hotspot Status', icon: 'wifi', color: 'blue', pill: 'LOCAL MODE', pillClass: 'local', noteLink: 'MikroTik integration in future version' }];


function renderMachines() {
  document.getElementById('machineList').innerHTML = MACHINES.map((m) => `
    <div class="machine-item">
      <div class="machine-item__icon ic-${m.color}">${ICONS[m.icon]}</div>
      <div class="machine-item__body">
        <div class="machine-item__name">${m.name}</div>
        <div class="machine-item__sub">${m.sub}</div>
        ${m.note ? `<div class="machine-item__note">${m.note}</div>` : ''}
        ${m.noteLink ? `<div class="machine-item__note machine-item__note--link">${m.noteLink}</div>` : ''}
      </div>
      <div class="machine-item__status">
        <span class="status-pill status-pill--${m.pillClass}">${m.pill}</span>
        ${m.help ? `<span class="help-icon">${ICONS.help}</span>` : ''}
      </div>
    </div>`).join('');
}

/* ============ USER MONITORING ============ */
const USERS = [
{ id: 'A1B2C3D4', status: 'active', net: true, remaining: '00:45:32', last: 1000, total: 55000, minutes: 550, updated: '10:24:10', createdAt: '15 May 2025 08:12:33', updatedFull: '15 May 2025 10:24:10', lastFull: 'Rp 1.000 (15 May 2025 10:24)', tx: 15 },
{ id: 'E5F6G7H8', status: 'ready', net: false, remaining: '00:00:00', last: 2000, total: 20000, minutes: 200, updated: '10:10:21', createdAt: '15 May 2025 07:40:10', updatedFull: '15 May 2025 10:10:21', lastFull: 'Rp 2.000 (15 May 2025 10:10)', tx: 8 },
{ id: 'I9J0K1L2', status: 'expired', net: false, remaining: '00:00:00', last: 1000, total: 15000, minutes: 150, updated: '09:45:03', createdAt: '15 May 2025 06:22:00', updatedFull: '15 May 2025 09:45:03', lastFull: 'Rp 1.000 (15 May 2025 09:45)', tx: 6 },
{ id: 'M3N4O5P6', status: 'active', net: true, remaining: '01:12:11', last: 5000, total: 75000, minutes: 750, updated: '10:20:55', createdAt: '15 May 2025 05:11:12', updatedFull: '15 May 2025 10:20:55', lastFull: 'Rp 5.000 (15 May 2025 10:20)', tx: 20 },
{ id: 'Q7R8S9T0', status: 'expired', net: false, remaining: '00:00:00', last: 500, total: 5000, minutes: 50, updated: '08:15:42', createdAt: '15 May 2025 04:03:30', updatedFull: '15 May 2025 08:15:42', lastFull: 'Rp 500 (15 May 2025 08:15)', tx: 3 }];


function renderUsers(list) {
  document.getElementById('userTableBody').innerHTML = list.map((u, i) => `
    <tr data-id="${u.id}">
      <td>${i + 1}</td>
      <td class="mono">${u.id}</td>
      <td><span class="badge badge--${u.status}">${u.status}</span></td>
      <td>
        <span class="net net--${u.net ? 'on' : 'off'}"><span class="net__dot"></span>${u.net ? 'ON' : 'OFF'}</span>
      </td>
      <td class="mono ${u.net ? 'text-green' : ''}">${u.remaining}</td>
      <td class="mono">${rp(u.last)}</td>
      <td class="mono">${rp(u.total)}</td>
      <td class="mono">${nf(u.minutes)}</td>
      <td class="mono">${u.updated}</td>
      <td><button class="eye-btn" data-id="${u.id}" aria-label="View ${u.id}">${ICONS.eye}</button></td>
    </tr>`).join('');

  document.querySelectorAll('.eye-btn').forEach((btn) => {
    btn.addEventListener('click', () => {
      const user = USERS.find((x) => x.id === btn.dataset.id);
      if (user) renderDetail(user);
    });
  });
}

/* ============ USER DETAIL ============ */
function renderDetail(u) {
  document.getElementById('detailId').textContent = u.id;
  const badge = document.getElementById('detailBadge');
  badge.textContent = u.status;
  badge.className = `badge badge--${u.status}`;

  const rows = [
  { icon: 'idCard', label: 'User ID', value: u.id },
  { icon: 'calendar', label: 'Created At', value: u.createdAt },
  { icon: 'clock', label: 'Updated At', value: u.updatedFull },
  { icon: 'activity', label: 'Status', value: `<span class="text-green">${u.status}</span>` },
  { icon: 'wifi', label: 'Internet Status', value: `<span class="text-green">${u.net ? 'Active' : 'Inactive'}</span>` },
  { icon: 'clock', label: 'Remaining Time', value: u.remaining },
  { icon: 'coins', label: 'Last Coin', value: u.lastFull },
  { icon: 'coins', label: 'Total Coin', value: rp(u.total) },
  { icon: 'clock', label: 'Total Minutes', value: nf(u.minutes) },
  { icon: 'receipt', label: 'Total Transactions', value: u.tx }];


  document.getElementById('detailList').innerHTML = rows.map((r) => `
    <li>
      <span class="dl-label">${ICONS[r.icon]}${r.label}</span>
      <span class="dl-value">${r.value}</span>
    </li>`).join('');
}

/* ============ TRANSACTION HISTORY ============ */
const TRANSACTIONS = [
{ time: '15 May 2025 10:24:00', coin: 1000, add: 10, total: 550 },
{ time: '15 May 2025 10:10:20', coin: 2000, add: 20, total: 540 },
{ time: '15 May 2025 09:40:15', coin: 5000, add: 50, total: 520 },
{ time: '15 May 2025 09:20:45', coin: 1000, add: 10, total: 470 },
{ time: '15 May 2025 08:55:30', coin: 2000, add: 20, total: 460 }];


function renderTransactions() {
  document.getElementById('txTableBody').innerHTML = TRANSACTIONS.map((t, i) => `
    <tr>
      <td>${i + 1}</td>
      <td class="mono">${t.time}</td>
      <td class="mono">${rp(t.coin)}</td>
      <td class="mono">${t.add}</td>
      <td class="mono">${nf(t.total)}</td>
    </tr>`).join('');
}

/* ============ USAGE STATISTICS ============ */
const USAGE = [
{ label: 'Most Used Coin', value: rp(1000), sub: '138 Transactions', icon: 'coins', color: 'purple' },
{ label: 'Largest Transaction', value: rp(10000), sub: '100 Minutes', icon: 'target', color: 'yellow' },
{ label: 'Average Coin', value: rp(5197), sub: 'Per Transaction', icon: 'trending', color: 'green' },
{ label: 'Average Minutes', value: '51.26', sub: 'Per Transaction', icon: 'userCheck', color: 'blue' },
{ label: 'Top User by Coin', value: 'D4E5F6G7', sub: rp(120000), icon: 'award', color: 'red' },
{ label: 'Top User by Minutes', value: 'H8I9J0K1', sub: '1.200 Minutes', icon: 'award', color: 'cyan' }];


function renderUsage() {
  document.getElementById('usageGrid').innerHTML = USAGE.map((u) => `
    <div class="usage-card">
      <div class="usage-card__icon ic-${u.color}">${ICONS[u.icon]}</div>
      <div class="usage-card__label">${u.label}</div>
      <div class="usage-card__value">${u.value}</div>
      <div class="usage-card__sub">${u.sub}</div>
    </div>`).join('');
}

/* ============ RECENT ACTIVITY ============ */
const ACTIVITY = [
{ time: '15 May 2025 10:24:00', user: 'A1B2C3D4', coin: 1000, min: 10 },
{ time: '15 May 2025 10:10:20', user: 'E5F6G7H8', coin: 2000, min: 20 },
{ time: '15 May 2025 10:05:15', user: 'M3N4O5P6', coin: 5000, min: 50 },
{ time: '15 May 2025 09:58:40', user: 'A1B2C3D4', coin: 1000, min: 10 },
{ time: '15 May 2025 09:45:22', user: 'I9J0K1L2', coin: 500, min: 5 }];


function renderActivity() {
  document.getElementById('timeline').innerHTML = ACTIVITY.map((a) => `
    <li>
      <div class="tl-icon ic-purple">${ICONS.coins}</div>
      <div class="tl-body">
        <div class="tl-time">${a.time}</div>
        <div class="tl-text">User <strong>${a.user}</strong> inserted ${rp(a.coin)}</div>
      </div>
      <span class="tl-min">+${a.min} min</span>
    </li>`).join('');
}

/* ============ REAL-TIME CLOCK ============ */
function tickClock() {
  const now = new Date();
  const pad = (n) => String(n).padStart(2, '0');
  document.getElementById('clock').textContent =
  `${pad(now.getHours())}:${pad(now.getMinutes())}:${pad(now.getSeconds())}`;
}

/* ============ SEARCH + NAV + REFRESH ============ */
function bindSearch() {
  const input = document.getElementById('userSearch');
  input.addEventListener('input', () => {
    const q = input.value.trim().toLowerCase();
    const filtered = USERS.filter((u) => u.id.toLowerCase().includes(q));
    renderUsers(filtered);
    document.getElementById('userCount').textContent =
    `Showing ${filtered.length ? 1 : 0} to ${filtered.length} of 128 users`;
  });
}

function bindNav() {
  document.querySelectorAll('.nav__item').forEach((item) => {
    item.addEventListener('click', (e) => {
      e.preventDefault();
      document.querySelectorAll('.nav__item').forEach((n) => n.classList.remove('nav__item--active'));
      item.classList.add('nav__item--active');
    });
  });
}

function bindRefresh() {
  const btn = document.getElementById('refreshBtn');
  btn.addEventListener('click', () => {
    const svg = btn.querySelector('svg');
    svg.animate(
      [{ transform: 'rotate(0deg)' }, { transform: 'rotate(360deg)' }],
      { duration: 500, easing: 'ease-in-out' }
    );
    document.getElementById('userSearch').value = '';
    renderUsers(USERS);
    document.getElementById('userCount').textContent = 'Showing 1 to 5 of 128 users';
  });
}

/* ============ INIT ============ */
document.addEventListener('DOMContentLoaded', () => {
  renderStats();
  renderMachines();
  renderUsers(USERS);
  renderDetail(USERS[0]);
  renderTransactions();
  renderUsage();
  renderActivity();
  bindSearch();
  bindNav();
  bindRefresh();
  tickClock();
  setInterval(tickClock, 1000);
});