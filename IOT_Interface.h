#ifndef IOT_INTERFACE_H
#define IOT_INTERFACE_H

// ====== GIAO DIỆN WEB TƯỜNG MINH - Đã Tối Ưu Hóa ======
// File này chứa HTML/CSS/JS inline để ESP32 serve
// Source files tách riêng trong thư mục interface/ để dễ trình bày

const char PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=5" />
  <meta name="description" content="ESP32 IoT Smart Light Control System - Điều khiển đèn thông minh qua WiFi" />
  <meta name="theme-color" content="#0f172a" />
  <meta name="mobile-web-app-capable" content="yes" />
  <meta name="apple-mobile-web-app-capable" content="yes" />
  <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent" />
  
  <title>ESP32 IoT Light Dashboard</title>
  
  <!-- Favicon inline -->
  <link rel="icon" href="data:image/svg+xml,<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='%2322d3ee'><path d='M13 2L3 14h9l-1 8 10-12h-9l1-8z'/></svg>" />
  
  <style>
    /* ===== BIẾN MÀU SẮC (CSS VARIABLES) ===== */
    :root {
      /* Background colors */
      --bg-primary: #0f172a;
      --bg-secondary: #1e293b;
      --bg-card: #111827;
      --bg-elevated: #1f2937;
      
      /* Text colors */
      --text-primary: #e5e7eb;
      --text-secondary: #94a3b8;
      --text-muted: #64748b;
      
      /* Theme colors */
      --accent: #22d3ee;
      --accent-hover: #06b6d4;
      --success: #10b981;
      --warning: #f59e0b;
      --danger: #ef4444;
      
      /* UI colors */
      --border: #1f2a3a;
      --shadow: rgba(0, 0, 0, 0.3);
      
      /* Transitions */
      --transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);
    }
    
    /* ===== RESET & BASE STYLES ===== */
    *,
    *::before,
    *::after {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
    }
    
    body {
      margin: 0;
      background: linear-gradient(135deg, var(--bg-primary) 0%, var(--bg-secondary) 100%);
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      color: var(--text-primary);
      line-height: 1.6;
      min-height: 100vh;
      overflow-x: hidden;
    }
    
    /* ===== ANIMATIONS ===== */
    @keyframes fadeIn {
      from {
        opacity: 0;
        transform: translateY(20px);
      }
      to {
        opacity: 1;
        transform: translateY(0);
      }
    }
    
    @keyframes pulse {
      0%, 100% {
        opacity: 1;
      }
      50% {
        opacity: 0.5;
      }
    }
    
    @keyframes spin {
      from {
        transform: rotate(0deg);
      }
      to {
        transform: rotate(360deg);
      }
    }
    
    @keyframes shimmer {
      0% {
        background-position: -1000px 0;
      }
      100% {
        background-position: 1000px 0;
      }
    }
    
    .fade-in {
      animation: fadeIn 0.6s ease-out forwards;
    }
    
    /* ===== LAYOUT ===== */
    .wrap {
      max-width: 1200px;
      margin: 0 auto;
      padding: 24px 16px;
    }
    
    .header {
      margin-bottom: 32px;
      animation: fadeIn 0.5s ease-out;
    }
    
    .header h1 {
      font-size: clamp(20px, 4vw, 28px);
      font-weight: 700;
      letter-spacing: -0.5px;
      display: flex;
      align-items: center;
      gap: 12px;
      color: var(--text-primary);
    }
    
    .icon-logo {
      width: 32px;
      height: 32px;
      color: var(--accent);
      filter: drop-shadow(0 0 8px rgba(34, 211, 238, 0.5));
    }
    
    /* ===== GRID SYSTEM ===== */
    .grid {
      display: grid;
      grid-template-columns: repeat(12, 1fr);
      gap: 20px;
    }
    
    .card {
      grid-column: span 12;
      background: var(--bg-card);
      border-radius: 16px;
      padding: 24px;
      box-shadow: 0 8px 30px var(--shadow);
      border: 1px solid var(--border);
      transition: var(--transition);
      position: relative;
      overflow: hidden;
    }
    
    .card::before {
      content: '';
      position: absolute;
      top: 0;
      left: 0;
      right: 0;
      height: 3px;
      background: linear-gradient(90deg, var(--accent-hover), var(--accent));
      opacity: 0;
      transition: var(--transition);
    }
    
    .card:hover {
      box-shadow: 0 12px 40px var(--shadow);
      border-color: var(--accent);
    }
    
    .card:hover::before {
      opacity: 1;
    }
    
    @media (min-width: 768px) {
      .card.h6 {
        grid-column: span 6;
      }
    }
    
    .card.full {
      grid-column: span 12;
    }
    
    /* ===== TYPOGRAPHY ===== */
    h2 {
      font-size: 18px;
      font-weight: 600;
      margin: 0 0 20px;
      color: var(--text-primary);
      display: flex;
      align-items: center;
      gap: 10px;
    }
    
    .icon {
      width: 20px;
      height: 20px;
      color: var(--accent);
    }
    
    /* ===== STATUS GRID ===== */
    .status-grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(140px, 1fr));
      gap: 16px;
      margin-bottom: 20px;
    }
    
    .kpi-card {
      background: var(--bg-elevated);
      border-radius: 12px;
      padding: 16px;
      border: 1px solid var(--border);
      transition: var(--transition);
    }
    
    .kpi-card:hover {
      transform: translateY(-2px);
      border-color: var(--accent);
    }
    
    .kpi-label {
      display: block;
      font-size: 12px;
      color: var(--text-secondary);
      margin-bottom: 8px;
      text-transform: uppercase;
      letter-spacing: 0.5px;
    }
    
    .kpi-value {
      display: block;
      font-size: 24px;
      font-weight: 700;
      color: var(--text-primary);
      margin-bottom: 8px;
    }
    
    .kpi-bar {
      height: 4px;
      background: var(--bg-secondary);
      border-radius: 2px;
      overflow: hidden;
    }
    
    .kpi-bar-fill {
      height: 100%;
      background: linear-gradient(90deg, var(--accent-hover), var(--accent));
      border-radius: 2px;
      transition: width 0.5s ease;
      width: 0%;
    }
    
    /* ===== STATUS CHIPS ===== */
    .chip-row {
      display: flex;
      gap: 10px;
      flex-wrap: wrap;
    }
    
    .chip {
      display: inline-flex;
      align-items: center;
      gap: 8px;
      padding: 8px 14px;
      border-radius: 20px;
      font-size: 13px;
      background: var(--bg-elevated);
      color: var(--text-secondary);
      border: 1px solid var(--border);
      transition: var(--transition);
      white-space: nowrap;
    }
    
    .chip:hover {
      border-color: var(--accent);
      transform: scale(1.05);
    }
    
    .chip-dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: var(--text-muted);
      animation: pulse 2s infinite;
    }
    
    .chip.ok {
      color: var(--success);
      background: rgba(16, 185, 129, 0.1);
      border-color: rgba(16, 185, 129, 0.3);
    }
    
    .chip.ok .chip-dot {
      background: var(--success);
    }
    
    .chip.warn {
      color: var(--warning);
      background: rgba(245, 158, 11, 0.1);
      border-color: rgba(245, 158, 11, 0.3);
    }
    
    .chip.warn .chip-dot {
      background: var(--warning);
    }
    
    .chip.danger {
      color: var(--danger);
      background: rgba(239, 68, 68, 0.1);
      border-color: rgba(239, 68, 68, 0.3);
    }
    
    .chip.danger .chip-dot {
      background: var(--danger);
    }
    
    /* ===== SEGMENT CONTROL ===== */
    .seg {
      display: inline-flex;
      border: 1px solid var(--border);
      border-radius: 12px;
      overflow: hidden;
      background: var(--bg-elevated);
    }
    
    .seg button {
      border: 0;
      padding: 12px 24px;
      background: transparent;
      color: var(--text-secondary);
      cursor: pointer;
      transition: var(--transition);
      font-size: 14px;
      font-weight: 500;
      display: flex;
      align-items: center;
      gap: 8px;
      border-right: 1px solid var(--border);
    }
    
    .seg button:last-child {
      border-right: 0;
    }
    
    .seg button:hover {
      background: rgba(34, 211, 238, 0.1);
      color: var(--accent);
    }
    
    .seg button.active {
      background: linear-gradient(90deg, var(--accent-hover), var(--accent));
      color: #001018;
    }
    
    .btn-icon {
      width: 18px;
      height: 18px;
    }
    
    /* ===== FORMS ===== */
    .config-grid {
      display: flex;
      flex-direction: column;
      gap: 16px;
      margin-bottom: 20px;
    }
    
    .form-row {
      display: flex;
      flex-direction: column;
      gap: 8px;
    }
    
    .form-row label {
      font-size: 14px;
      font-weight: 500;
      color: var(--text-secondary);
    }
    
    .input-group {
      display: flex;
      gap: 12px;
      align-items: center;
    }
    
    input[type="range"] {
      flex: 1;
      height: 6px;
      background: var(--bg-elevated);
      border-radius: 3px;
      outline: none;
      -webkit-appearance: none;
    }
    
    input[type="range"]::-webkit-slider-thumb {
      -webkit-appearance: none;
      width: 18px;
      height: 18px;
      background: linear-gradient(135deg, var(--accent-hover), var(--accent));
      border-radius: 50%;
      cursor: pointer;
      box-shadow: 0 2px 8px rgba(34, 211, 238, 0.4);
      transition: var(--transition);
    }
    
    input[type="range"]::-webkit-slider-thumb:hover {
      transform: scale(1.2);
    }
    
    input[type="number"],
    input[type="text"],
    select {
      background: var(--bg-elevated);
      color: var(--text-primary);
      border: 1px solid var(--border);
      padding: 10px 14px;
      border-radius: 10px;
      font-size: 14px;
      transition: var(--transition);
      width: 100%;
    }
    
    input[type="number"] {
      width: 100px;
    }
    
    input:focus,
    select:focus {
      outline: none;
      border-color: var(--accent);
      box-shadow: 0 0 0 3px rgba(34, 211, 238, 0.1);
    }
    
    /* ===== BUTTONS ===== */
    .btn-group {
      display: flex;
      gap: 12px;
      flex-wrap: wrap;
    }
    
    button {
      background: var(--bg-elevated);
      color: var(--text-primary);
      border: 1px solid var(--border);
      padding: 12px 20px;
      border-radius: 10px;
      cursor: pointer;
      transition: var(--transition);
      font-size: 14px;
      font-weight: 500;
      display: inline-flex;
      align-items: center;
      gap: 8px;
      white-space: nowrap;
    }
    
    button:hover {
      transform: translateY(-2px);
      box-shadow: 0 4px 12px rgba(0, 0, 0, 0.3);
    }
    
    button:active {
      transform: translateY(0);
    }
    
    .btn-primary {
      border-color: transparent;
      background: linear-gradient(90deg, var(--accent-hover), var(--accent));
      color: #001018;
    }
    
    .btn-primary:hover {
      box-shadow: 0 4px 16px rgba(34, 211, 238, 0.4);
    }
    
    .btn-secondary {
      background: var(--bg-elevated);
      color: var(--text-primary);
    }
    
    .btn-success {
      background: var(--success);
      border-color: var(--success);
      color: white;
    }
    
    .btn-success:hover {
      box-shadow: 0 4px 16px rgba(16, 185, 129, 0.4);
    }
    
    .btn-danger {
      background: var(--danger);
      border-color: var(--danger);
      color: white;
    }
    
    .btn-danger:hover {
      box-shadow: 0 4px 16px rgba(239, 68, 68, 0.4);
    }
    
    .btn-clear {
      background: transparent;
      border: none;
      padding: 4px;
      width: 28px;
      height: 28px;
      margin-left: auto;
    }
    
    .btn-clear:hover {
      color: var(--danger);
    }
    
    .btn-clear svg {
      width: 18px;
      height: 18px;
    }
    
    /* ===== MANUAL CONTROLS ===== */
    .manual-controls {
      display: flex;
      gap: 12px;
      margin-bottom: 16px;
    }
    
    .manual-controls button {
      flex: 1;
    }
    
    /* ===== HINTS ===== */
    .hint {
      font-size: 13px;
      color: var(--text-muted);
      display: flex;
      align-items: center;
      gap: 8px;
      margin: 0;
    }
    
    .icon-hint {
      width: 16px;
      height: 16px;
      color: var(--text-muted);
    }
    
    /* ===== LOG DISPLAY ===== */
    #log {
      height: 200px;
      overflow: auto;
      background: var(--bg-elevated);
      border: 1px solid var(--border);
      border-radius: 10px;
      padding: 12px;
      font-family: 'Courier New', 'Consolas', monospace;
      font-size: 12px;
      line-height: 1.6;
      color: var(--text-secondary);
      margin: 0;
    }
    
    #log::-webkit-scrollbar {
      width: 8px;
    }
    
    #log::-webkit-scrollbar-track {
      background: var(--bg-secondary);
      border-radius: 4px;
    }
    
    #log::-webkit-scrollbar-thumb {
      background: var(--border);
      border-radius: 4px;
    }
    
    #log::-webkit-scrollbar-thumb:hover {
      background: var(--accent);
    }
    
    /* ===== FOOTER ===== */
    .footer {
      margin-top: 40px;
      padding-top: 20px;
      border-top: 1px solid var(--border);
      animation: fadeIn 0.6s ease-out;
    }
    
    .footer-content {
      display: flex;
      justify-content: space-between;
      align-items: center;
      flex-wrap: wrap;
      gap: 16px;
      font-size: 13px;
      color: var(--text-muted);
    }
    
    .footer code {
      background: var(--bg-elevated);
      padding: 4px 8px;
      border-radius: 4px;
      font-size: 12px;
      color: var(--accent);
    }
    
    .connection-status {
      display: flex;
      align-items: center;
      gap: 8px;
    }
    
    .status-dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: var(--text-muted);
      animation: pulse 2s infinite;
    }
    
    .connection-status.connected .status-dot {
      background: var(--success);
    }
    
    .connection-status.disconnected .status-dot {
      background: var(--danger);
    }
    
    /* ===== DISABLED STATE ===== */
    .disabled {
      opacity: 0.5;
      pointer-events: none;
      filter: grayscale(0.5);
    }
    
    /* ===== LOADING STATE ===== */
    .loading {
      position: relative;
      pointer-events: none;
      opacity: 0.7;
    }
    
    .loading::after {
      content: '';
      position: absolute;
      top: 50%;
      left: 50%;
      width: 20px;
      height: 20px;
      margin: -10px 0 0 -10px;
      border: 2px solid var(--border);
      border-top-color: var(--accent);
      border-radius: 50%;
      animation: spin 0.6s linear infinite;
      z-index: 10;
    }
    
    /* ===== PERFORMANCE OPTIMIZATIONS ===== */
    .card,
    button,
    .chip {
      transform: translateZ(0);
      backface-visibility: hidden;
    }
    
    /* ===== ACCESSIBILITY ===== */
    :focus-visible {
      outline: 2px solid var(--accent);
      outline-offset: 2px;
      border-radius: 4px;
    }
    
    button:focus-visible,
    input:focus-visible,
    select:focus-visible {
      outline: 2px solid var(--accent);
      outline-offset: 2px;
    }
    
    /* ===== RESPONSIVE DESIGN ===== */
    @media (max-width: 768px) {
      .wrap {
        padding: 16px 12px;
      }
      
      .card {
        padding: 20px;
      }
      
      .header h1 {
        font-size: 20px;
      }
      
      .status-grid {
        grid-template-columns: repeat(2, 1fr);
      }
      
      .btn-group,
      .manual-controls {
        flex-direction: column;
      }
      
      .seg {
        width: 100%;
      }
      
      .seg button {
        flex: 1;
      }
      
      .footer-content {
        flex-direction: column;
        text-align: center;
      }
    }
    
    @media (max-width: 480px) {
      .status-grid {
        grid-template-columns: 1fr;
      }
      
      .chip-row {
        flex-direction: column;
      }
      
      .chip {
        width: 100%;
        justify-content: center;
      }
    }
  </style>
</head>

<body>
  <div class="wrap">
    <!-- ========== HEADER ========== -->
    <header class="header">
      <h1>
        <svg class="icon-logo" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
          <path d="M13 2L3 14h9l-1 8 10-12h-9l1-8z"/>
        </svg>
        ESP32 IoT Light Dashboard
      </h1>
    </header>

    <div class="grid">
      <!-- ========== TRẠNG THÁI ========== -->
      <section class="card h6 fade-in" aria-label="Trạng thái hệ thống">
        <h2>
          <svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <circle cx="12" cy="12" r="10"/>
            <path d="M12 6v6l4 2"/>
          </svg>
          Trạng thái thời gian thực
        </h2>
        
        <div class="status-grid" id="statusGrid">
          <!-- Cảm biến LDR -->
          <div class="kpi-card" role="status" aria-live="polite">
            <span class="kpi-label">Cảm biến LDR</span>
            <b class="kpi-value" id="ldr" aria-label="Giá trị LDR">--</b>
            <div class="kpi-bar" role="progressbar" aria-valuenow="0" aria-valuemin="0" aria-valuemax="4095">
              <div class="kpi-bar-fill" id="ldrBar"></div>
            </div>
          </div>
          
          <!-- Độ sáng -->
          <div class="kpi-card" role="status" aria-live="polite">
            <span class="kpi-label">Độ sáng</span>
            <b class="kpi-value" id="dark" aria-label="Trạng thái ánh sáng">--</b>
          </div>
          
          <!-- Chuyển động PIR -->
          <div class="kpi-card" role="status" aria-live="polite">
            <span class="kpi-label">Chuyển động PIR</span>
            <b class="kpi-value" id="pir" aria-label="Trạng thái PIR">--</b>
          </div>
          
          <!-- Trạng thái đèn -->
          <div class="kpi-card" role="status" aria-live="polite">
            <span class="kpi-label">Trạng thái đèn</span>
            <b class="kpi-value" id="led" aria-label="Trạng thái LED">--</b>
          </div>
        </div>
        
        <!-- Status chips -->
        <div class="chip-row">
          <span class="chip" id="modeChip">
            <span class="chip-dot"></span>
            Light Mode: --
          </span>
          <span class="chip" id="sysChip">
            <span class="chip-dot"></span>
            System: --
          </span>
          <span class="chip" id="relayChip">
            <span class="chip-dot"></span>
            Relay: --
          </span>
          <span class="chip" id="ipChip">
            <span class="chip-dot"></span>
            IP: --
          </span>
        </div>
      </section>

      <!-- ========== CHẾ ĐỘ HỆ THỐNG ========== -->
      <section class="card h6 fade-in" style="animation-delay: 0.1s">
        <h2>
          <svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <rect x="3" y="3" width="18" height="18" rx="2" ry="2"/>
            <line x1="9" y1="9" x2="15" y2="15"/>
            <line x1="15" y1="9" x2="9" y2="15"/>
          </svg>
          Chế độ hệ thống
        </h2>
        
        <div class="seg" id="sysSeg">
          <button data-val="0" id="sysAuto">
            <svg class="btn-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <circle cx="12" cy="12" r="3"/>
              <path d="M12 1v6m0 6v6m8.66-15.66l-4.24 4.24m-4.24 4.24L3.34 22.66M23 12h-6m-6 0H1m20.66 8.66l-4.24-4.24m-4.24-4.24L3.34 1.34"/>
            </svg>
            Tự động
          </button>
          <button data-val="1" id="sysManual">
            <svg class="btn-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M9 11l3 3L22 4"/>
              <path d="M21 12v7a2 2 0 01-2 2H5a2 2 0 01-2-2V5a2 2 0 012-2h11"/>
            </svg>
            Thủ công
          </button>
        </div>
        
        <p class="hint">
          <svg class="icon-hint" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <circle cx="12" cy="12" r="10"/>
            <path d="M12 16v-4m0-4h.01"/>
          </svg>
          <span>Auto: theo LDR/PIR · Manual: bạn điều khiển</span>
        </p>
      </section>

      <!-- ========== CẤU HÌNH TỰ ĐỘNG ========== -->
      <section class="card h6 fade-in" style="animation-delay: 0.2s">
        <h2>
          <svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <circle cx="12" cy="12" r="3"/>
            <path d="M19.4 15a1.65 1.65 0 00.33 1.82l.06.06a2 2 0 010 2.83 2 2 0 01-2.83 0l-.06-.06a1.65 1.65 0 00-1.82-.33 1.65 1.65 0 00-1 1.51V21a2 2 0 01-2 2 2 2 0 01-2-2v-.09A1.65 1.65 0 009 19.4a1.65 1.65 0 00-1.82.33l-.06.06a2 2 0 01-2.83 0 2 2 0 010-2.83l.06-.06a1.65 1.65 0 00.33-1.82 1.65 1.65 0 00-1.51-1H3a2 2 0 01-2-2 2 2 0 012-2h.09A1.65 1.65 0 004.6 9a1.65 1.65 0 00-.33-1.82l-.06-.06a2 2 0 010-2.83 2 2 0 012.83 0l.06.06a1.65 1.65 0 001.82.33H9a1.65 1.65 0 001-1.51V3a2 2 0 012-2 2 2 0 012 2v.09a1.65 1.65 0 001 1.51 1.65 1.65 0 001.82-.33l.06-.06a2 2 0 012.83 0 2 2 0 010 2.83l-.06.06a1.65 1.65 0 00-.33 1.82V9a1.65 1.65 0 001.51 1H21a2 2 0 012 2 2 2 0 01-2 2h-.09a1.65 1.65 0 00-1.51 1z"/>
          </svg>
          Cấu hình tự động
        </h2>
        
        <div class="config-grid">
          <div class="form-row">
            <label>Ngưỡng LDR</label>
            <div class="input-group">
              <input type="range" id="th" min="0" max="4095" step="1">
              <input type="number" id="thNum" min="0" max="4095" step="1">
            </div>
          </div>
          
          <div class="form-row">
            <label>Hysteresis</label>
            <div class="input-group">
              <input type="range" id="hyst" min="0" max="300" step="1">
              <input type="number" id="hystNum" min="0" max="300" step="1">
            </div>
          </div>
          
          <div class="form-row">
            <label>Giữ sáng (ms)</label>
            <input type="number" id="hold" min="0" max="10000" step="100">
          </div>
          
          <div class="form-row">
            <label>Light Mode</label>
            <select id="mode">
              <option value="0">Sáng liên tục / Tối theo PIR</option>
              <option value="1">Tối liên tục / Sáng theo PIR</option>
            </select>
          </div>
          
          <div class="form-row">
            <label>Relay active LOW</label>
            <select id="inv">
              <option value="0">No (Active HIGH)</option>
              <option value="1">Yes (Active LOW)</option>
            </select>
          </div>
        </div>
        
        <div class="btn-group">
          <button class="btn-primary" id="save">
            <svg class="btn-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M19 21H5a2 2 0 01-2-2V5a2 2 0 012-2h11l5 5v11a2 2 0 01-2 2z"/>
              <polyline points="17 21 17 13 7 13 7 21"/>
              <polyline points="7 3 7 8 15 8"/>
            </svg>
            Lưu cấu hình
          </button>
          <button class="btn-secondary" id="refresh">
            <svg class="btn-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M21.5 2v6h-6M2.5 22v-6h6M2 11.5a10 10 0 0118.8-4.3M22 12.5a10 10 0 01-18.8 4.2"/>
            </svg>
            Làm mới
          </button>
        </div>
      </section>

      <!-- ========== ĐIỀU KHIỂN THỦ CÔNG ========== -->
      <section class="card h6 fade-in" style="animation-delay: 0.3s">
        <h2>
          <svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <path d="M12 2v20M17 5H9.5a3.5 3.5 0 000 7h5a3.5 3.5 0 010 7H6"/>
          </svg>
          Điều khiển thủ công
        </h2>
        
        <div id="manualRow" class="manual-controls">
          <button class="btn-success" id="on">
            <svg class="btn-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M13 2L3 14h9l-1 8 10-12h-9l1-8z"/>
            </svg>
            Bật đèn
          </button>
          <button class="btn-danger" id="off">
            <svg class="btn-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <circle cx="12" cy="12" r="10"/>
              <line x1="15" y1="9" x2="9" y2="15"/>
            </svg>
            Tắt đèn
          </button>
        </div>
        
        <p class="hint">
          <svg class="icon-hint" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <path d="M10.29 3.86L1.82 18a2 2 0 001.71 3h16.94a2 2 0 001.71-3L13.71 3.86a2 2 0 00-3.42 0z"/>
            <line x1="12" y1="9" x2="12" y2="13"/>
            <line x1="12" y1="17" x2="12.01" y2="17"/>
          </svg>
          Chỉ hoạt động khi hệ thống ở chế độ Thủ công
        </p>
      </section>

      <!-- ========== LOG ========== -->
      <section class="card full fade-in" style="animation-delay: 0.4s">
        <h2>
          <svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" aria-hidden="true">
            <path d="M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z"/>
            <polyline points="14 2 14 8 20 8"/>
            <line x1="16" y1="13" x2="8" y2="13"/>
            <line x1="16" y1="17" x2="8" y2="17"/>
          </svg>
          Nhật ký hoạt động
          <button class="btn-clear" id="clearLog" title="Xóa log">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <polyline points="3 6 5 6 21 6"/>
              <path d="M19 6v14a2 2 0 01-2 2H7a2 2 0 01-2-2V6m3 0V4a2 2 0 012-2h4a2 2 0 012 2v2"/>
            </svg>
          </button>
        </h2>
        <pre id="log"></pre>
      </section>
    </div>

    <!-- ========== FOOTER ========== -->
    <footer class="footer">
      <div class="footer-content">
        <span>API: <code>/api/state</code>, <code>/api/config</code>, <code>/api/manual</code></span>
        <span class="connection-status" id="connStatus">
          <span class="status-dot"></span>
          Đang kết nối...
        </span>
      </div>
    </footer>
  </div>

  <!-- ========== JAVASCRIPT ========== -->
  <script>
    // ===== CONFIGURATION =====
    const CONFIG = {
      UPDATE_INTERVAL: 1000,
      RETRY_DELAY: 3000,
      MAX_RETRIES: 3,
      DEBOUNCE_DELAY: 300,
      CONNECTION_TIMEOUT: 5000
    };
    
    // ===== UTILITY FUNCTIONS =====
    const $ = (selector) => document.querySelector(selector);
    const $$ = (selector) => document.querySelectorAll(selector);
    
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
    
    const log = (message, type = 'info') => {
      const logEl = $('#log');
      const timestamp = new Date().toLocaleTimeString('vi-VN');
      const icons = {
        info: 'ℹ️',
        success: '✅',
        warning: '⚠️',
        error: '❌'
      };
      const icon = icons[type] || icons.info;
      logEl.textContent += `[${timestamp}] ${icon} ${message}\n`;
      logEl.scrollTop = logEl.scrollHeight;
    };
    
    // ===== UI ELEMENTS =====
    const ui = {
      ldr: $('#ldr'),
      ldrBar: $('#ldrBar'),
      dark: $('#dark'),
      pir: $('#pir'),
      led: $('#led'),
      th: $('#th'),
      thNum: $('#thNum'),
      hyst: $('#hyst'),
      hystNum: $('#hystNum'),
      hold: $('#hold'),
      mode: $('#mode'),
      inv: $('#inv'),
      modeChip: $('#modeChip'),
      sysChip: $('#sysChip'),
      relayChip: $('#relayChip'),
      ipChip: $('#ipChip'),
      manualRow: $('#manualRow'),
      sysAuto: $('#sysAuto'),
      sysManual: $('#sysManual'),
      sysSeg: $('#sysSeg'),
      save: $('#save'),
      refresh: $('#refresh'),
      on: $('#on'),
      off: $('#off'),
      clearLog: $('#clearLog'),
      connStatus: $('#connStatus')
    };
    
    // ===== APPLICATION STATE =====
    let appState = {
      isConnected: false,
      lastUpdate: 0,
      systemMode: 0,
      isManual: false
    };
    
    let retryCount = 0;
    
    // ===== INPUT SYNCHRONIZATION =====
    const syncInputs = () => {
      const pairs = [['th', 'thNum'], ['hyst', 'hystNum']];
      pairs.forEach(([rangeId, numberId]) => {
        ui[rangeId].addEventListener('input', () => {
          ui[numberId].value = ui[rangeId].value;
        });
        ui[numberId].addEventListener('input', () => {
          ui[rangeId].value = ui[numberId].value;
        });
      });
    };
    
    // ===== UI UPDATE FUNCTIONS =====
    const updateSegmentControl = (value) => {
      $$('#sysSeg button').forEach(btn => {
        btn.classList.toggle('active', btn.dataset.val === String(value));
      });
    };
    
    const updateManualUI = (systemMode) => {
      const isManual = Number(systemMode) === 1;
      appState.isManual = isManual;
      appState.systemMode = systemMode;
      ui.manualRow.classList.toggle('disabled', !isManual);
      ui.sysChip.textContent = 'System: ' + (isManual ? 'Thủ công' : 'Tự động');
      ui.sysChip.classList.toggle('ok', !isManual);
      ui.sysChip.classList.toggle('warn', isManual);
      updateSegmentControl(systemMode);
    };
    
    const updateConnectionStatus = (connected) => {
      appState.isConnected = connected;
      ui.connStatus.textContent = connected ? 'Đã kết nối' : 'Mất kết nối';
      ui.connStatus.classList.toggle('connected', connected);
      ui.connStatus.classList.toggle('disconnected', !connected);
    };
    
    // ===== API FUNCTIONS =====
    const fetchState = async () => {
      try {
        const controller = new AbortController();
        const timeoutId = setTimeout(() => controller.abort(), CONFIG.CONNECTION_TIMEOUT);
        
        const response = await fetch('/api/state', {
          signal: controller.signal,
          cache: 'no-cache',
          headers: { 'Cache-Control': 'no-cache' }
        });
        
        clearTimeout(timeoutId);
        
        if (!response.ok) {
          throw new Error(`HTTP ${response.status}: ${response.statusText}`);
        }
        
        const data = await response.json();
        retryCount = 0;
        appState.lastUpdate = Date.now();
        
        // Update LDR
        const ldrValue = data.ldr;
        const ldrPercent = (ldrValue / 4095) * 100;
        ui.ldr.textContent = ldrValue;
        ui.ldrBar.style.width = ldrPercent + '%';
        const progressBar = ui.ldrBar.parentElement;
        if (progressBar) {
          progressBar.setAttribute('aria-valuenow', ldrValue);
          progressBar.setAttribute('aria-label', `LDR: ${ldrValue} / 4095`);
        }
        
        // Update status
        ui.dark.innerHTML = data.isDark ? '<span class="chip warn">🌙 Tối</span>' : '<span class="chip ok">☀️ Sáng</span>';
        ui.pir.innerHTML = data.pir ? '<span class="chip ok">👁️ Phát hiện</span>' : '<span class="chip">💤 Không</span>';
        ui.led.innerHTML = data.led ? '<span class="chip ok">💡 BẬT</span>' : '<span class="chip">💡 TẮT</span>';
        
        // Update config
        ui.th.value = ui.thNum.value = data.threshold;
        ui.hyst.value = ui.hystNum.value = data.hyst;
        ui.hold.value = data.hold_ms;
        ui.mode.value = data.mode;
        ui.inv.value = data.invert;
        
        // Update chips
        const modeText = data.mode == 0 ? 'Sáng liên tục / Tối theo PIR' : 'Tối liên tục / Sáng theo PIR';
        ui.modeChip.innerHTML = '<span class="chip-dot"></span>Light Mode: ' + modeText;
        ui.relayChip.innerHTML = '<span class="chip-dot"></span>Relay: ' + (data.invert ? 'Active LOW' : 'Active HIGH');
        if (data.ip) {
          ui.ipChip.innerHTML = '<span class="chip-dot"></span>IP: ' + data.ip;
        }
        
        updateManualUI(data.system);
        updateConnectionStatus(true);
        
      } catch (error) {
        if (error.name === 'AbortError') {
          log('Kết nối timeout - Kiểm tra ESP32', 'error');
        } else {
          log('Lỗi lấy trạng thái: ' + error.message, 'error');
        }
        updateConnectionStatus(false);
        retryCount++;
        if (retryCount < CONFIG.MAX_RETRIES) {
          setTimeout(fetchState, CONFIG.RETRY_DELAY);
        } else {
          log('Đã thử lại ' + CONFIG.MAX_RETRIES + ' lần. Vui lòng kiểm tra kết nối.', 'warning');
        }
      }
    };
    
    const saveConfig = async () => {
      const params = new URLSearchParams({
        threshold: ui.th.value,
        hyst: ui.hyst.value,
        hold: ui.hold.value,
        mode: ui.mode.value,
        invert: ui.inv.value
      });
      
      try {
        ui.save.classList.add('loading');
        const response = await fetch('/api/config', {
          method: 'POST',
          headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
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
        ui.save.classList.remove('loading');
      }
    };
    
    const setSystemMode = async (value) => {
      const params = new URLSearchParams({ system: String(value) });
      
      try {
        const response = await fetch('/api/config', {
          method: 'POST',
          headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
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
    const setupEventListeners = () => {
      ui.sysAuto.addEventListener('click', () => setSystemMode(0));
      ui.sysManual.addEventListener('click', () => setSystemMode(1));
      ui.save.addEventListener('click', saveConfig);
      ui.refresh.addEventListener('click', fetchState);
      ui.on.addEventListener('click', () => manualControl(true));
      ui.off.addEventListener('click', () => manualControl(false));
      ui.clearLog.addEventListener('click', () => {
        $('#log').textContent = '';
        log('Log đã được xóa', 'info');
      });
      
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
    
    const startAutoUpdate = () => {
      if (updateInterval) {
        clearInterval(updateInterval);
      }
      updateInterval = setInterval(fetchState, CONFIG.UPDATE_INTERVAL);
    };
    
    const stopAutoUpdate = () => {
      if (updateInterval) {
        clearInterval(updateInterval);
        updateInterval = null;
      }
    };
    
    // ===== INITIALIZATION =====
    const init = () => {
      log('🚀 Dashboard khởi động...', 'info');
      
      syncInputs();
      
      ui.thNum.addEventListener('input', debounce(() => {
        ui.th.value = ui.thNum.value;
      }, CONFIG.DEBOUNCE_DELAY));
      
      ui.hystNum.addEventListener('input', debounce(() => {
        ui.hyst.value = ui.hystNum.value;
      }, CONFIG.DEBOUNCE_DELAY));
      
      setupEventListeners();
      fetchState();
      startAutoUpdate();
      
      document.addEventListener('visibilitychange', () => {
        if (document.hidden) {
          stopAutoUpdate();
        } else {
          startAutoUpdate();
        }
      });
      
      log('✨ Dashboard sẵn sàng!', 'success');
    };
    
    // Start when DOM is ready
    if (document.readyState === 'loading') {
      document.addEventListener('DOMContentLoaded', init);
    } else {
      init();
    }
    
    // Export for debugging
    window.iotApp = {
      state: appState,
      ui: ui,
      fetchState,
      saveConfig,
      setSystemMode,
      manualControl,
      log,
      startAutoUpdate,
      stopAutoUpdate
    };
    
    console.log('💡 IoT App loaded. Debug: window.iotApp');
  </script>
</body>
</html>
)rawliteral";

#endif // IOT_INTERFACE_H
