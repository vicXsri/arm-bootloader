
# Bare‑Metal Bootloader Course – Exercises & Final Projects

A structured collection of modules and mini‑projects built while completing a bare‑metal **Cortex‑M bootloader** course.  
The repository progresses from MCU driver bring‑up → linker mastery → bootloader design → multi‑app handover → final UART bootloader.

> **MCU/Board:** _Replace with your exact target, e.g., STM32F4xx / NUCLEO‑F446RE_  
> **Toolchain:** `arm-none-eabi-gcc`, `make` (or STM32CubeIDE)  
> **Debug:** OpenOCD / ST‑Link  
> **Host OS:** Linux/macOS/Windows

---

## ✨ What’s inside

- **From first principles**: FPU, UART, timebase, and GPIO drivers (no HAL).
- **Linker literacy**: Custom sections, memory layout, and storage partitions for boot/app.
- **Bootloader v1 → v2**:  
  - v1: minimal jump‑to‑app with vector relocation  
  - v2: adds image verification + basic protocol hooks
- **Multi‑app demos**: `app1`, `app2`, and “factory”/“default” app fallbacks.
- **Final UART bootloader**: receive, validate, write to flash, and handover.


