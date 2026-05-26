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
