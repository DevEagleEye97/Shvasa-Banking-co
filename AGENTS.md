# Shvasa Bank — Virtual Indian ATM System
## Agent Architecture, Security & Implementation Documentation

> **Status:** Completed, Hardened & Validated  
> **Created by:** Team Bhairava — "Dhanush Gangadhar"  
> **Target Audience:** Engineering & CS Students, Evaluators, and AI Agent Engineers  
> **Core Educational Objective:** Demonstrate how foundational C programming concepts (`int`, `char` arrays, `printf`, `scanf`, `if/else`, `switch/case`, loops, arithmetic & logical operators, and buffer-safe input handling) power an interactive ATM simulation alongside a security-hardened Node.js/Express backend.

---

## 1. Executive Summary

**Shvasa Bank** is a virtual Indian ATM banking simulation featuring:
- **Vanilla HTML5, CSS3 & JavaScript Frontend** with physical ATM bezel, animated debit card insertion/ejection, cash shutter & note dispenser, thermal receipt modal, Web Audio API synthesizer, and an educational C logic comparison panel.
- **Standalone C Program (`c-program/atm.c`)** implementing strict logic parity with buffer-safe input validation, array-based session Mini-Statement, and Security PIN Change.
- **Hardened Node.js / Express Backend (`server.js` + Vercel Serverless `api/index.js`)** with layered routes, controllers, services, validation, sanitization, rate limiting, and strict security headers.

---

## 2. Project Directory Structure

```
banking/
├── index.html                    # Semantic HTML5 ATM UI (bezel, screens, modals, C logic panel)
├── style.css                     # Glassmorphism emerald/gold theme, 3D card & shutter animations
├── script.js                     # Interactive ATM engine, localStorage persistence & Web Audio FX
├── build.cjs                     # ESM-safe CommonJS build script copying frontend assets to public/
├── public/                       # Static web build output served exclusively by Express
│   ├── index.html
│   ├── style.css
│   └── script.js
├── server.js                     # Express backend with Helmet CSP, rate limits & hardened static serving
├── api/index.js                  # Vercel serverless entry exporting Express app
├── vercel.json                   # Vercel rewrites and security response headers
├── package.json                  # Project manifest ("type": "module", build: "node build.cjs")
├── controllers/                  # Request handlers (auth, account, transaction, system)
├── routes/atmRoutes.js           # REST API route definitions
├── services/                     # Business logic (account, session, transaction)
├── middleware/                   # Error handling, logging, Joi validation & XSS/proto sanitizer
├── utils/index.js                # Shared helpers
├── c-program/
│   └── atm.c                     # Standalone C program (PIN, Deposit, Withdraw, Mini-Statement, Change PIN)
├── AGENTS.md                     # This document
└── README.md                     # Setup guide and academic disclaimers
```

---

## 3. Core Banking & UI Features

- **Welcome / Idle Screen:** Luxury emerald & gold Shvasa Bank terminal with Team Bhairava — "Dhanush Gangadhar" credit badge.
- **Card Insertion & PIN Authentication:** 3D animated card slot, 4-digit masked PIN keypad (`1234` default), physical keyboard support, and 3-attempt lockout timer (30s).
- **Exclusive Screen Routing (`showScreen`):** Every service panel (`dashboardScreen`, `depositScreen`, `withdrawScreen`, `confirmWithdrawScreen`, `processingScreen`, `cashScreen`, `balanceScreen`, `netBankingScreen`, `ejectScreen`, `thankYouScreen`) is tracked in `allScreens` so switching services always hides the previous screen cleanly.
- **Cash Deposit (`#depositBtn`):** Quick selectors (`₹500`–`₹10,000`) + custom input, validates `> 0` and multiples of `₹100`, processes through `processingScreen`, records `Cash Deposit`, updates balance, and transitions to the **Print Receipt** success screen (`DEPOSIT SUCCESSFUL`, `+ ₹amount`).
- **Cash Withdrawal (`#withdrawBtn`):** Validates `> 0`, multiples of `₹100`, and sufficient balance; confirmation breakdown; motorized cash shutter & note animation; **Print Receipt** modal.
- **Check Balance & Net Banking:** Real-time balance view, transaction history ledger (`+` emerald for deposits, `-` for withdrawals), account details, and **Security → Change Security PIN** (persisted in `localStorage` under `shvasa_pin`; resets to `1234` via Reset Demo Account).
- **Card Ejection & Session Reset:** Reverse card animation, Thank You screen, and clean reset.

---

## 4. C Program Architecture (`c-program/atm.c`)

Compiles cleanly with `gcc -Wall -Wextra` (zero warnings):
- `clear_input_buffer()`: Flushes `stdin` until `\n` or `EOF` on every invalid `scanf` across PIN entry, main menu, deposit, withdrawal, and PIN change — eliminating infinite menu loops.
- `record_transaction()`: Maintains a sliding window of the latest 5 session transactions (`history_amounts[5]`, `history_types[5][16]`, `transaction_count`) using `snprintf` + `memcpy`.
- **Menu Options (`1–6`):**
  1. Check Account Balance
  2. Deposit Cash (validated, updates ledger + history)
  3. Withdraw Money (validated, updates ledger + history)
  4. Mini-Statement / Recent Activity (formatted table + ledger balance)
  5. Change Security PIN (verifies current PIN, validates 4-digit range `1000–9999` & confirmation match)
  6. Eject Card / Exit (`while (choice != 6)`)

---

## 5. Security Hardening (Web & Files)

### Express Server (`server.js`)
- **Disabled `X-Powered-By`** (`app.disable('x-powered-by')`) to avoid fingerprinting the server stack.
- **Strict Helmet CSP & Defense-in-Depth Headers:** `default-src 'self'`, `script-src 'self'`, `object-src 'none'`, `frame-ancestors 'none'`, `base-uri 'self'`, Google Fonts allowlisted for styles/fonts, `Permissions-Policy`, `X-Content-Type-Options: nosniff`, `X-Frame-Options: DENY`, and `Referrer-Policy: strict-origin-when-cross-origin`.
- **Safe Static File Serving:** Removed root directory exposure (`express.static(__dirname)`). Static files are now served **exclusively** from `public/` with `dotfiles: 'deny'`.
- **Explicit Source & Dotfile Denylist:** Returns `403 Forbidden` for any request matching dotfiles (`/.env`, `/.git`), server/config files (`server.js`, `build.cjs`, `package.json`, `vercel.json`, `AGENTS.md`, `README.md`), or source folders (`controllers/`, `services/`, `middleware/`, `routes/`, `utils/`, `c-program/`).
- **Rate Limiting:** Global limiter (`100 req / 15 min`) plus stricter `authLimiter` (`15 req / 15 min`) mounted on `/api/auth`.
- **Tightened Body Limits:** Reduced JSON and URL-encoded body size limits from `10mb` to `16kb`.

### Input Sanitization (`middleware/sanitizer.js`)
- Recursively strips `<script>` tags, `javascript:` URIs, inline event handlers (`on*=`), and angle brackets.
- **Prototype Pollution Guard:** Drops `__proto__`, `constructor`, and `prototype` keys during recursive object sanitization.

### Vercel & Repository Protection (`vercel.json`, `.gitignore`)
- `vercel.json` enforces `X-Content-Type-Options`, `X-Frame-Options: DENY`, `Referrer-Policy`, `Permissions-Policy`, and `Strict-Transport-Security` (HSTS) on all routes.
- `.gitignore` excludes `node_modules/`, `.env`, `.env.*`, compiled binaries (`*.exe`, `*.out`), logs, and local tooling caches (`.kilo/`).

---

## 6. Verification Checklist

| Check | Command / Flow | Result |
|---|---|---|
| C Compilation | `gcc -Wall -Wextra -fsyntax-only c-program/atm.c` | Zero warnings / errors |
| C Runtime Flow | PIN `1234` → `abc` (safe error) → Deposit `1000` → Withdraw `2000` → Mini-Statement → Change PIN `5678` → Exit | Passed |
| JS Syntax Check | `node --check script.js`, `node --check server.js`, `node --check middleware/sanitizer.js` | Passed |
| Build Pipeline | `node build.cjs` (copies `index.html`, `style.css`, `script.js` → `public/`) | Passed |
| Web Security | Direct requests to `/.env`, `/server.js`, `/package.json`, `/c-program/atm.c` return `403 Forbidden` | Verified |
| Disclaimer | Educational simulation only — do **not** use real banking credentials or PINs | Active |
