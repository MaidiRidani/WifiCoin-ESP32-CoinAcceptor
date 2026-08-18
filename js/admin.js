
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

/* ============ LIVE DATA FROM localStorage ============ */

/** Reserved keys that are NOT user IDs */
const RESERVED_KEYS = new Set(['wificoin_transactions']);

function getAllUsers() {
  const users = [];
  for (let i = 0; i < localStorage.length; i++) {
    const key = localStorage.key(i);
    if (RESERVED_KEYS.has(key)) continue;
    try {
      const u = JSON.parse(localStorage.getItem(key));
      if (u && u.userId) users.push(u);
    } catch (e) { /* skip malformed keys */ }
  }
  return users;
}

function getAllTransactions() {
  try {
    return JSON.parse(localStorage.getItem('wificoin_transactions') || '[]');
  } catch (e) { return []; }
}

function formatTs(ts) {
  if (!ts) return '—';
  return new Date(ts).toLocaleString('id-ID', { hour12: false });
}

function computeRemainingStr(u) {
  if (!u.expiresAt || u.expiresAt <= Date.now()) return '00:00:00';
  const secs = Math.max(0, Math.floor((u.expiresAt - Date.now()) / 1000));
  const h = String(Math.floor(secs / 3600)).padStart(2, '0');
  const m = String(Math.floor((secs % 3600) / 60)).padStart(2, '0');
  const s = String(secs % 60).padStart(2, '0');
  return `${h}:${m}:${s}`;
}

/* ============ STAT CARDS ============ */
function renderStats() {
  const users = getAllUsers();
  const now = Date.now();
  const active = users.filter(u => u.expiresAt && u.expiresAt > now);
  const ready = users.filter(u => u.status === 'ready' && !(u.expiresAt && u.expiresAt > now));
  const expired = users.filter(u => u.status === 'expired' || (!u.expiresAt || u.expiresAt <= now));
  const totalCoin = users.reduce((s, u) => s + (u.totalCoin || 0), 0);
  const totalMinutes = users.reduce((s, u) => s + (u.totalMinutes || 0), 0);
  const totalTx = users.reduce((s, u) => s + (u.txCount || 0), 0);
  const avgPerUser = users.length ? Math.round(totalCoin / users.length) : 0;

  const STATS = [
    { label: 'Total User', value: String(users.length), desc: 'All registered users', icon: 'users', color: 'blue' },
    { label: 'User Active', value: String(active.length), desc: 'Internet currently active', icon: 'userCheck', color: 'green' },
    { label: 'User Ready', value: String(ready.length), desc: 'Ready to use', icon: 'userClock', color: 'yellow' },
    { label: 'User Expired', value: String(expired.length), desc: 'Session expired', icon: 'userX', color: 'red' },
    { label: 'Total Coin', value: rp(totalCoin), desc: 'Total coin received', icon: 'coins', color: 'purple' },
    { label: 'Total Minutes', value: nf(totalMinutes), desc: 'Total minutes provided', icon: 'clock', color: 'blue' },
    { label: 'Total Transactions', value: String(totalTx), desc: 'Total coin transactions', icon: 'receipt', color: 'cyan' },
    { label: 'Average per User', value: rp(avgPerUser), desc: 'Average coin per user', icon: 'trending', color: 'yellow' }
  ];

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

let esp32Status = 'DISCONNECTED';
let wsStatus = 'DISCONNECTED';
/* ============ MACHINE STATUS ============ */
const MACHINES = [
  {
    name: 'ESP32',
    sub: 'Connection with ESP32',
    icon: 'cpu',
    color: 'green',
    pill: 'DISCONNECTED',
    pillClass: 'expired'
  },
  {
    name: 'WebSocket',
    sub: 'WebSocket Server',
    icon: 'wifi',
    color: 'green',
    pill: 'DISCONNECTED',
    pillClass: 'expired'
  },
  {
    name: 'Coin Acceptor',
    sub: 'Coin Acceptor Device',
    icon: 'coinAcceptor',
    color: 'yellow',
    pill: 'UNKNOWN',
    pillClass: 'unknown',
    help: true,
    note: 'Heartbeat not available in this version'
  },
  {
    name: 'Hotspot (Local)',
    sub: 'Local Hotspot Status',
    icon: 'wifi',
    color: 'blue',
    pill: 'LOCAL MODE',
    pillClass: 'local',
    noteLink: 'MikroTik integration in future version'
  }
];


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
let currentUsers = [];

function renderUsers(list) {
  currentUsers = list;
  const tbody = document.getElementById('userTableBody');
  if (list.length === 0) {
    tbody.innerHTML = '<tr><td colspan="10" style="text-align:center;padding:2rem;opacity:0.5;">No users found in storage.</td></tr>';
    return;
  }
  tbody.innerHTML = list.map((u, i) => {
    const status = (u.expiresAt && u.expiresAt > Date.now()) ? 'active'
                  : (u.status === 'ready') ? 'ready' : 'expired';
    const netOn = status === 'active';
    const remaining = computeRemainingStr(u);
    return `<tr data-id="${u.userId}">
      <td>${i + 1}</td>
      <td class="mono">${u.userId}</td>
      <td><span class="badge badge--${status}">${status}</span></td>
      <td>
        <span class="net net--${netOn ? 'on' : 'off'}"><span class="net__dot"></span>${netOn ? 'ON' : 'OFF'}</span>
      </td>
      <td class="mono ${netOn ? 'text-green' : ''}">${remaining}</td>
      <td class="mono">${rp(u.lastCoin || 0)}</td>
      <td class="mono">${rp(u.totalCoin || 0)}</td>
      <td class="mono">${nf(u.totalMinutes || 0)}</td>
      <td class="mono">${formatTs(u.createdAt).split(',')[0] || '—'}</td>
      <td><button class="eye-btn" data-id="${u.userId}" aria-label="View ${u.userId}">${ICONS.eye}</button></td>
    </tr>`;
  }).join('');

  document.querySelectorAll('.eye-btn').forEach((btn) => {
    btn.addEventListener('click', () => {
      const user = currentUsers.find((x) => x.userId === btn.dataset.id);
      if (user) renderDetail(user);
    });
  });
}

/* ============ USER DETAIL ============ */
function renderDetail(u) {
  const uid = u.userId || u.id;
  document.getElementById('detailId').textContent = uid;
  const status = (u.expiresAt && u.expiresAt > Date.now()) ? 'active'
                : (u.status === 'ready') ? 'ready' : 'expired';
  const badge = document.getElementById('detailBadge');
  badge.textContent = status;
  badge.className = `badge badge--${status}`;

  const rows = [
    { icon: 'idCard', label: 'User ID', value: uid },
    { icon: 'calendar', label: 'Created At', value: formatTs(u.createdAt) },
    { icon: 'clock', label: 'Updated At', value: '—' },
    { icon: 'activity', label: 'Status', value: `<span class="text-green">${status}</span>` },
    { icon: 'wifi', label: 'Internet Status', value: `<span class="text-green">${status === 'active' ? 'Active' : 'Inactive'}</span>` },
    { icon: 'clock', label: 'Remaining Time', value: computeRemainingStr(u) },
    { icon: 'coins', label: 'Last Coin', value: rp(u.lastCoin || 0) },
    { icon: 'coins', label: 'Total Coin', value: rp(u.totalCoin || 0) },
    { icon: 'clock', label: 'Total Minutes', value: nf(u.totalMinutes || 0) },
    { icon: 'receipt', label: 'Total Transactions', value: u.txCount || 0 }];

  document.getElementById('detailList').innerHTML = rows.map((r) => `
    <li>
      <span class="dl-label">${ICONS[r.icon]}${r.label}</span>
      <span class="dl-value">${r.value}</span>
    </li>`).join('');
}

/* ============ TRANSACTION HISTORY ============ */
function renderTransactions() {
  const txLog = getAllTransactions().slice().reverse().slice(0, 50);
  const tbody = document.getElementById('txTableBody');
  if (txLog.length === 0) {
    tbody.innerHTML = '<tr><td colspan="5" style="text-align:center;padding:2rem;opacity:0.5;">No transactions recorded yet.</td></tr>';
    return;
  }
  // Running cumulative total (reverse again to go chronological)
  let cumulative = 0;
  const withTotal = txLog.slice().reverse().map(t => { cumulative += t.minutes; return { ...t, cumulative }; }).reverse();
  tbody.innerHTML = withTotal.map((t, i) => `
    <tr>
      <td>${i + 1}</td>
      <td class="mono">${formatTs(t.timestamp)}</td>
      <td class="mono">${rp(t.value)}</td>
      <td class="mono">${t.minutes}</td>
      <td class="mono">${nf(withTotal[withTotal.length - 1].cumulative - (withTotal[i + 1] ? withTotal[i + 1].cumulative : 0) + withTotal[i].cumulative)}</td>
    </tr>`).join('');
}

/* ============ USAGE STATISTICS ============ */
function renderUsage() {
  const txLog = getAllTransactions();
  const users = getAllUsers();
  if (txLog.length === 0) {
    document.getElementById('usageGrid').innerHTML = '<p style="opacity:0.5;text-align:center;padding:1rem;">No usage data yet.</p>';
    return;
  }
  // Most used coin
  const coinCounts = {};
  txLog.forEach(t => { coinCounts[t.value] = (coinCounts[t.value] || 0) + 1; });
  const mostUsedCoin = Object.entries(coinCounts).sort((a, b) => b[1] - a[1])[0];
  // Largest transaction
  const largestTx = txLog.reduce((max, t) => t.value > max.value ? t : max, txLog[0]);
  // Averages
  const totalTxCoin = txLog.reduce((s, t) => s + t.value, 0);
  const totalTxMin = txLog.reduce((s, t) => s + t.minutes, 0);
  const avgCoin = Math.round(totalTxCoin / txLog.length);
  const avgMin = (totalTxMin / txLog.length).toFixed(1);
  // Top users
  const topByCoin = users.sort((a, b) => (b.totalCoin || 0) - (a.totalCoin || 0))[0];
  const topByMin = users.slice().sort((a, b) => (b.totalMinutes || 0) - (a.totalMinutes || 0))[0];

  const USAGE = [
    { label: 'Most Used Coin', value: rp(Number(mostUsedCoin[0])), sub: `${mostUsedCoin[1]} Transactions`, icon: 'coins', color: 'purple' },
    { label: 'Largest Transaction', value: rp(largestTx.value), sub: `${largestTx.minutes} Minutes`, icon: 'target', color: 'yellow' },
    { label: 'Average Coin', value: rp(avgCoin), sub: 'Per Transaction', icon: 'trending', color: 'green' },
    { label: 'Average Minutes', value: avgMin, sub: 'Per Transaction', icon: 'userCheck', color: 'blue' },
    { label: 'Top User by Coin', value: topByCoin ? topByCoin.userId : '—', sub: topByCoin ? rp(topByCoin.totalCoin || 0) : '—', icon: 'award', color: 'red' },
    { label: 'Top User by Minutes', value: topByMin ? topByMin.userId : '—', sub: topByMin ? `${nf(topByMin.totalMinutes || 0)} Minutes` : '—', icon: 'award', color: 'cyan' }
  ];

  document.getElementById('usageGrid').innerHTML = USAGE.map((u) => `
    <div class="usage-card">
      <div class="usage-card__icon ic-${u.color}">${ICONS[u.icon]}</div>
      <div class="usage-card__label">${u.label}</div>
      <div class="usage-card__value">${u.value}</div>
      <div class="usage-card__sub">${u.sub}</div>
    </div>`).join('');
}

/* ============ RECENT ACTIVITY ============ */
function renderActivity() {
  const txLog = getAllTransactions().slice().reverse().slice(0, 10);
  const el = document.getElementById('timeline');
  if (txLog.length === 0) {
    el.innerHTML = '<li style="opacity:0.5;list-style:none;padding:1rem;">No activity recorded yet.</li>';
    return;
  }
  el.innerHTML = txLog.map((a) => `
    <li>
      <div class="tl-icon ic-purple">${ICONS.coins}</div>
      <div class="tl-body">
        <div class="tl-time">${formatTs(a.timestamp)}</div>
        <div class="tl-text">User <strong>${a.userId}</strong> inserted ${rp(a.value)}</div>
      </div>
      <span class="tl-min">+${a.minutes} min</span>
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
    const users = getAllUsers();
    const filtered = users.filter((u) => u.userId.toLowerCase().includes(q));
    renderUsers(filtered);
    document.getElementById('userCount').textContent =
      `Showing ${filtered.length} of ${users.length} users`;
  });
}

function bindNav() {
  const VIEW_TITLES = {
    'overview': 'Dashboard Overview',
    'machine-status': 'Machine Status',
    'user-monitoring': 'User Monitoring',
    'transactions': 'Transaction History',
    'activity': 'Activity & Statistics',
    'settings': 'Settings'
  };

  document.querySelectorAll('.nav__item').forEach((item) => {
    item.addEventListener('click', (e) => {
      e.preventDefault();
      const viewId = item.dataset.view;

      // Update active nav item
      document.querySelectorAll('.nav__item').forEach((n) => n.classList.remove('nav__item--active'));
      item.classList.add('nav__item--active');

      // Hide all views, show the target
      document.querySelectorAll('.view').forEach((v) => v.classList.remove('view--active'));
      const targetView = document.getElementById('view-' + viewId);
      if (targetView) targetView.classList.add('view--active');

      // Update topbar title
      const titleEl = document.getElementById('topbarTitle');
      if (titleEl) titleEl.textContent = VIEW_TITLES[viewId] || viewId;
    });
  });
}

function refreshAll() {

  const users = getAllUsers();

  renderStats();
  renderUsers(users);

  if (users.length > 0) {
    renderDetail(users[0]);
  }

  renderTransactions();
  renderUsage();
  renderActivity();


  // =====================================================
  // TERAPKAN STATUS ESP32
  // =====================================================

  const esp32Machine =
    MACHINES.find(m => m.name === 'ESP32');

  if (esp32Machine) {

    if (esp32Status === 'CONNECTED') {

      esp32Machine.pill = 'CONNECTED';
      esp32Machine.pillClass = 'connected';

    } else {

      esp32Machine.pill = 'DISCONNECTED';
      esp32Machine.pillClass = 'expired';

    }

  }


  // =====================================================
  // TERAPKAN STATUS WEBSOCKET
  // =====================================================

  const wsMachine =
    MACHINES.find(m => m.name === 'WebSocket');

  if (wsMachine) {

    if (wsStatus === 'CONNECTED') {

      wsMachine.pill = 'CONNECTED';
      wsMachine.pillClass = 'connected';

    } else {

      wsMachine.pill = 'DISCONNECTED';
      wsMachine.pillClass = 'expired';

    }

  }


  // Render machine hanya saat refresh
  renderMachines();


  const count =
    document.getElementById('userCount');

  if (count) {

    count.textContent =
      `Showing ${users.length} of ${users.length} users`;

  }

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
    refreshAll();
  });
}

/* ============ INIT ============ */
document.addEventListener('DOMContentLoaded', () => {

  // ===============================
  // INITIAL DASHBOARD
  // ===============================

  refreshAll();
  renderMachines();
  bindSearch();
  bindNav();
  bindRefresh();
  tickClock();

  setInterval(tickClock, 1000);

  // Data dashboard
  setInterval(refreshAll, 2000);


  // ===============================
  // ESP32 STATUS LISTENER
  // ===============================
  window.addEventListener('esp32StatusChanged', (e) => {

    const newStatus = e.detail.status;

    console.log(
      '[DASHBOARD] ESP32 status:',
      newStatus
    );

    // Simpan status terbaru
    esp32Status = newStatus;

    // Update object mesin
    const esp32Machine =
      MACHINES.find(m => m.name === 'ESP32');

    if (!esp32Machine) return;

    if (newStatus === 'CONNECTED') {

      esp32Machine.pill = 'CONNECTED';
      esp32Machine.pillClass = 'connected';

    } else {

      esp32Machine.pill = 'DISCONNECTED';
      esp32Machine.pillClass = 'expired';

    }

    // Langsung update UI
    renderMachines();

  });


  // ===============================
  // WEBSOCKET STATUS LISTENER
  // ===============================
  window.addEventListener('wsStatusChanged', (e) => {

    const newStatus = e.detail.status;

    console.log(
      '[DASHBOARD] WebSocket status:',
      newStatus
    );

    wsStatus = newStatus;

    const wsMachine =
      MACHINES.find(m => m.name === 'WebSocket');

    if (!wsMachine) return;

    if (newStatus === 'CONNECTED') {

      wsMachine.pill = 'CONNECTED';
      wsMachine.pillClass = 'connected';

    } else {

      wsMachine.pill = 'DISCONNECTED';
      wsMachine.pillClass = 'expired';

    }

    renderMachines();

  });


  // ===============================
  // MULAI HEARTBEAT ESP32
  // ===============================

  startESP32Heartbeat();


  // ===============================
  // LOAD CONFIG + WEBSOCKET
  // ===============================

  fetch('data/config.json')
    .then(response => response.json())
    .then(cfg => {

      window.config = cfg;

      if (window.wifiCoinApi) {
        window.wifiCoinApi.init();
      }

    })
    .catch(err => {
      console.error(
        'Failed to load config',
        err
      );
    });

});

