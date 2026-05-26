# Stock Analyzer — C

A command-line stock analysis tool written in C that computes key 
technical indicators from CSV price data. Built to understand the 
mechanics of these calculations before abstracting them away into 
libraries.

## What it computes

- **RSI** (Relative Strength Index) — 14-period, with Wilder's 
  smoothing method
- **MACD** — EMA chain (12/26/9), outputs MACD line, signal line, 
  and histogram
- **Volume metrics** — total volume, average volume, RVOL 
  (Relative Volume), and VWAP using typical price formula
- **Historical Volatility** — 10-day HV using log returns, 
  annualized with √252

## How it works

Feed it any CSV file with columns in this format:
Date, Open, High, Low, Close, Volume

The tool reads the file, strips the header, parses each row, and 
runs the selected calculation. A sample `data.csv` is included for 
testing.

Navigation is arrow-key driven in the terminal.

## Running it

Compiled and tested on Windows using Dev-C++. Requires `conio.h` 
so it is Windows-only for now.

```bash
# Compile with GCC
gcc main.c signup.c homeScreen.c rsi_calc.c macd_calc.c mv_calc.c hv_calc.c end.c -o stock_analyzer -lm

# Run
./stock_analyzer
```

Default credentials: `Admin` / `Password`

## Why I built this

I wanted to understand RSI and MACD at the implementation level — 
not just use them as black-box indicators. Writing the smoothing 
loops and log-return calculations in C made the math concrete in a 
way that using a Python library wouldn't have.

This project later became the foundation for a more advanced 
financial analysis platform built with Python, FastAPI, and an 
agentic coding tool.
