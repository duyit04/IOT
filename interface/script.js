/**
 * ================================================================
 * ESP32 IOT LIGHT DASHBOARD - JAVASCRIPT
 * Xử lý logic giao diện và giao tiếp với ESP32
 * Tối ưu hóa: Debounce, Error handling, Performance
 * ================================================================
 */

// ===== CONFIGURATION =====
const CONFIG = {
  UPDATE_INTERVAL: 1000,        // 1 giây
  RETRY_DELAY: 3000,            // 3 giây khi lỗi
  MAX_RETRIES: 3,               // Số lần retry tối đa
  DEBOUNCE_DELAY: 300,          // Debounce cho input
  CONNECTION_TIMEOUT: 5000      // Timeout 5 giây
};

// ===== UTILITY FUNCTIONS =====

/**
 * Debounce function để tối ưu performance
 * @param {Function} func - Function cần debounce
 * @param {number} wait - Thời gian chờ (ms)
 * @returns {Function}
 */
const debounce = (func, wait) => {
  let timeout;
  return function executedFunction(...args) {
    const later = () => {
      clearTimeout(timeout);
      func(...args);
    };
    clearTimeout(timeout);
    timeout = setTimeout(later, wait);
  };
};

/**
 * Query selector shorthand
 * @param {string} selector - CSS selector
 * @returns {HTMLElement}
 */
const $ = (selector) => document.querySelector(selector);

/**
 * Query selector all shorthand
 * @param {string} selector - CSS selector
 * @returns {NodeList}
 */
const $$ = (selector) => document.querySelectorAll(selector);

/**
 * Logger with timestamp and icons
 * @param {string} message - Log message
 * @param {string} type - Log type (info|success|warning|error)
 */
const log = (message, type = 'info') => {
  const logEl = $('#log');
  const timestamp = new Date().toLocaleTimeString('vi-VN');
  
  // Icon mapping
  const icons = {
    info: 'ℹ️',
    success: '✅',
    warning: '⚠️',
    error: '❌'
  };
  
  const icon = icons[type] || icons.info;
  logEl.textContent += `[${timestamp}] ${icon} ${message}\n`;
  
  // Auto-scroll to bottom
  logEl.scrollTop = logEl.scrollHeight;
};

// ===== UI ELEMENTS =====

/**
 * Cache all UI elements for performance
 */
const ui = {
  // Status displays
  ldr: $('#ldr'),
  ldrBar: $('#ldrBar'),
  dark: $('#dark'),
  pir: $('#pir'),
  led: $('#led'),
  
  // Config inputs
  th: $('#th'),
  thNum: $('#thNum'),
  hyst: $('#hyst'),
  hystNum: $('#hystNum'),
  hold: $('#hold'),
  mode: $('#mode'),
  inv: $('#inv'),
  
  // Status chips
  modeChip: $('#modeChip'),
  sysChip: $('#sysChip'),
  relayChip: $('#relayChip'),
  ipChip: $('#ipChip'),
  
  // Controls
  manualRow: $('#manualRow'),
  sysAuto: $('#sysAuto'),
  sysManual: $('#sysManual'),
  sysSeg: $('#sysSeg'),
  
  // Buttons
  save: $('#save'),
  refresh: $('#refresh'),
  on: $('#on'),
  off: $('#off'),
  clearLog: $('#clearLog'),
  
  // Status
  connStatus: $('#connStatus')
};

// ===== APPLICATION STATE =====

/**
 * Global application state
 */
let appState = {
  isConnected: false,
  lastUpdate: 0,
  systemMode: 0,
  isManual: false
};

// ===== INPUT SYNCHRONIZATION =====

/**
 * Sync range slider with number input
 */
const syncInputs = () => {
  const pairs = [
    ['th', 'thNum'],      // LDR threshold
    ['hyst', 'hystNum']   // Hysteresis
  ];
  
  pairs.forEach(([rangeId, numberId]) => {
    // Range → Number
    ui[rangeId].addEventListener('input', () => {
      ui[numberId].value = ui[rangeId].value;
    });
    
    // Number → Range
    ui[numberId].addEventListener('input', () => {
      ui[rangeId].value = ui[numberId].value;
    });
  });
};

// ===== UI UPDATE FUNCTIONS =====

/**
 * Update segment control active state
 * @param {number} value - 0 for auto, 1 for manual
 */
const updateSegmentControl = (value) => {
  $$('#sysSeg button').forEach(btn => {
    const isActive = btn.dataset.val === String(value);
    btn.classList.toggle('active', isActive);
  });
};

/**
 * Update manual control UI based on system mode
 * @param {number} systemMode - System mode (0=auto, 1=manual)
 */
const updateManualUI = (systemMode) => {
  const isManual = Number(systemMode) === 1;
  
  // Update state
  appState.isManual = isManual;
  appState.systemMode = systemMode;
  
  // Enable/disable manual controls
  ui.manualRow.classList.toggle('disabled', !isManual);
  
  // Update system chip
  ui.sysChip.textContent = 'System: ' + (isManual ? 'Thủ công' : 'Tự động');
  ui.sysChip.classList.toggle('ok', !isManual);
  ui.sysChip.classList.toggle('warn', isManual);
  
  // Update segment control
  updateSegmentControl(systemMode);
};

/**
 * Update connection status indicator
 * @param {boolean} connected - Connection status
 */
const updateConnectionStatus = (connected) => {
  appState.isConnected = connected;
  
  ui.connStatus.textContent = connected ? 'Đã kết nối' : 'Mất kết nối';
  ui.connStatus.classList.toggle('connected', connected);
  ui.connStatus.classList.toggle('disconnected', !connected);
};

// ===== API FUNCTIONS =====

/**
 * Fetch current state from ESP32 với retry logic
 */
let retryCount = 0;
const fetchState = async () => {
  try {
    // Tạo AbortController để timeout
    const controller = new AbortController();
    const timeoutId = setTimeout(() => controller.abort(), CONFIG.CONNECTION_TIMEOUT);
    
    const response = await fetch('/api/state', {
      signal: controller.signal,
      cache: 'no-cache',
      headers: {
        'Cache-Control': 'no-cache'
      }
    });
    
    clearTimeout(timeoutId);
    
    if (!response.ok) {
      throw new Error(`HTTP ${response.status}: ${response.statusText}`);
    }
    
    const data = await response.json();
    
    // Reset retry count khi thành công
    retryCount = 0;
    appState.lastUpdate = Date.now();
    
    // Update LDR display and progress bar với animation
    const ldrValue = data.ldr;
    const ldrPercent = (ldrValue / 4095) * 100;
    ui.ldr.textContent = ldrValue;
    ui.ldrBar.style.width = ldrPercent + '%';
    
    // Update aria-valuenow cho accessibility
    const progressBar = ui.ldrBar.parentElement;
    if (progressBar) {
      progressBar.setAttribute('aria-valuenow', ldrValue);
      progressBar.setAttribute('aria-label', `LDR: ${ldrValue} / 4095`);
    }
    
    // Update dark/light status
    if (data.isDark) {
      ui.dark.innerHTML = '<span class="chip warn">🌙 Tối</span>';
    } else {
      ui.dark.innerHTML = '<span class="chip ok">☀️ Sáng</span>';
    }
    
    // Update PIR status
    if (data.pir) {
      ui.pir.innerHTML = '<span class="chip ok">👁️ Phát hiện</span>';
    } else {
      ui.pir.innerHTML = '<span class="chip">💤 Không</span>';
    }
    
    // Update LED status
    if (data.led) {
      ui.led.innerHTML = '<span class="chip ok">💡 BẬT</span>';
    } else {
      ui.led.innerHTML = '<span class="chip">💡 TẮT</span>';
    }
    
    // Update configuration values
    ui.th.value = ui.thNum.value = data.threshold;
    ui.hyst.value = ui.hystNum.value = data.hyst;
    ui.hold.value = data.hold_ms;
    ui.mode.value = data.mode;
    ui.inv.value = data.invert;
    
    // Update mode chip
    const modeText = data.mode == 0 
      ? 'Sáng liên tục / Tối theo PIR' 
      : 'Tối liên tục / Sáng theo PIR';
    ui.modeChip.innerHTML = '<span class="chip-dot"></span>Light Mode: ' + modeText;
    
    // Update relay chip
    const relayText = data.invert ? 'Active LOW' : 'Active HIGH';
    ui.relayChip.innerHTML = '<span class="chip-dot"></span>Relay: ' + relayText;
    
    // Update IP chip
    if (data.ip) {
      ui.ipChip.innerHTML = '<span class="chip-dot"></span>IP: ' + data.ip;
    }
    
    // Update system mode
    updateManualUI(data.system);
    
    // Update connection status
    updateConnectionStatus(true);
    
  } catch (error) {
    // Xử lý lỗi timeout
    if (error.name === 'AbortError') {
      log('Kết nối timeout - Kiểm tra ESP32', 'error');
    } else {
      log('Lỗi lấy trạng thái: ' + error.message, 'error');
    }
    
    updateConnectionStatus(false);
    
    // Retry logic
    retryCount++;
    if (retryCount < CONFIG.MAX_RETRIES) {
      setTimeout(fetchState, CONFIG.RETRY_DELAY);
    } else {
      log('Đã thử lại ' + CONFIG.MAX_RETRIES + ' lần. Vui lòng kiểm tra kết nối.', 'warning');
    }
  }
};

/**
 * Save configuration to ESP32
 */
const saveConfig = async () => {
  const params = new URLSearchParams({
    threshold: ui.th.value,
    hyst: ui.hyst.value,
    hold: ui.hold.value,
    mode: ui.mode.value,
    invert: ui.inv.value
  });
  
  try {
    // Show loading state
    ui.save.classList.add('loading');
    
    const response = await fetch('/api/config', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: params
    });
    
    if (response.ok) {
      log('Đã lưu cấu hình tự động', 'success');
      await fetchState();
    } else {
      log('Lưu cấu hình thất bại', 'error');
    }
    
  } catch (error) {
    log('Lỗi lưu cấu hình: ' + error.message, 'error');
  } finally {
    // Remove loading state
    ui.save.classList.remove('loading');
  }
};

/**
 * Set system mode (Auto/Manual)
 * @param {number} value - 0 for auto, 1 for manual
 */
const setSystemMode = async (value) => {
  const params = new URLSearchParams({
    system: String(value)
  });
  
  try {
    const response = await fetch('/api/config', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/x-www-form-urlencoded'
      },
      body: params
    });
    
    if (response.ok) {
      const modeName = value == 1 ? 'Thủ công' : 'Tự động';
      log('Chuyển chế độ hệ thống: ' + modeName, 'success');
      updateManualUI(value);
      await fetchState();
    } else {
      log('Đổi chế độ hệ thống thất bại', 'error');
    }
    
  } catch (error) {
    log('Lỗi setSystem: ' + error.message, 'error');
  }
};

/**
 * Manual LED control
 * @param {boolean} turnOn - True to turn on, false to turn off
 */
const manualControl = async (turnOn) => {
  try {
    const response = await fetch('/api/manual?led=' + (turnOn ? 1 : 0), {
      method: 'POST'
    });
    
    if (response.ok) {
      log('Thủ công: ' + (turnOn ? 'BẬT' : 'TẮT') + ' đèn', 'success');
      await fetchState();
    } else {
      log('Không thực hiện được - Hãy chuyển sang chế độ Thủ công trước', 'warning');
    }
    
  } catch (error) {
    log('Lỗi điều khiển thủ công: ' + error.message, 'error');
  }
};

// ===== EVENT LISTENERS =====

/**
 * Setup all event listeners
 */
const setupEventListeners = () => {
  // System mode buttons
  ui.sysAuto.addEventListener('click', () => setSystemMode(0));
  ui.sysManual.addEventListener('click', () => setSystemMode(1));
  
  // Config buttons
  ui.save.addEventListener('click', saveConfig);
  ui.refresh.addEventListener('click', fetchState);
  
  // Manual control buttons
  ui.on.addEventListener('click', () => manualControl(true));
  ui.off.addEventListener('click', () => manualControl(false));
  
  // Clear log button
  ui.clearLog.addEventListener('click', () => {
    $('#log').textContent = '';
    log('Log đã được xóa', 'info');
  });
  
  // Keyboard shortcuts
  document.addEventListener('keydown', (e) => {
    if (e.ctrlKey || e.metaKey) {
      switch(e.key) {
        case 's':
          e.preventDefault();
          saveConfig();
          break;
        case 'r':
          e.preventDefault();
          fetchState();
          break;
      }
    }
  });
};

// ===== AUTO UPDATE =====

let updateInterval;

/**
 * Start auto-update polling với config
 */
const startAutoUpdate = () => {
  if (updateInterval) {
    clearInterval(updateInterval);
  }
  updateInterval = setInterval(fetchState, CONFIG.UPDATE_INTERVAL);
};

/**
 * Stop auto-update polling
 */
const stopAutoUpdate = () => {
  if (updateInterval) {
    clearInterval(updateInterval);
    updateInterval = null;
  }
};

// ===== INITIALIZATION =====

/**
 * Initialize the dashboard
 */
const init = () => {
  log('🚀 Dashboard khởi động...', 'info');
  
    // Setup input synchronization với debounce
    syncInputs();
    
    // Debounce cho number inputs để tránh spam API
    ui.thNum.addEventListener('input', debounce(() => {
      ui.th.value = ui.thNum.value;
    }, CONFIG.DEBOUNCE_DELAY));
    
    ui.hystNum.addEventListener('input', debounce(() => {
      ui.hyst.value = ui.hystNum.value;
    }, CONFIG.DEBOUNCE_DELAY));
    
    // Setup event listeners
    setupEventListeners();
  
  // Initial state fetch
  fetchState();
  
  // Start auto-update
  startAutoUpdate();
  
  // Handle page visibility (pause updates when tab is hidden)
  document.addEventListener('visibilitychange', () => {
    if (document.hidden) {
      stopAutoUpdate();
    } else {
      startAutoUpdate();
    }
  });
  
  log('✨ Dashboard sẵn sàng!', 'success');
};

// ===== START APPLICATION =====

// Wait for DOM to be ready
if (document.readyState === 'loading') {
  document.addEventListener('DOMContentLoaded', init);
} else {
  // DOM is already ready
  init();
}

// ===== EXPORT FOR DEBUGGING =====

/**
 * Expose API for debugging in console
 * Usage: window.iotApp.fetchState()
 */
window.iotApp = {
  // State
  state: appState,
  ui: ui,
  
  // API functions
  fetchState,
  saveConfig,
  setSystemMode,
  manualControl,
  
  // Utils
  log,
  
  // Control
  startAutoUpdate,
  stopAutoUpdate
};

console.log('💡 IoT App loaded. Debug: window.iotApp');

