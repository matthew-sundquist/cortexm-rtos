# Cortex-M RTOS

A preemptive RTOS written from scratch for ARM Cortex-M microcontrollers, with a focus on low-level kernel and hardware development.

## Features

* Preemptive, priority-based scheduling
* PendSV context switching
* Task creation and sleeping
* Priority bitmap for efficient task selection
* Semaphores and mutexes
* Interrupt-safe synchronization
* Kernel assertions and unit tests
* STM32 Ethernet DMA driver
* RX/TX DMA descriptor rings
* Zero-copy packet reception
* Cortex-M7 cache maintenance for DMA
* ARP table and protocol

## Project Structure

```text
cortexm-rtos/
├── kernel/          # Core RTOS functionality
├── arch/            # Cortex-M architecture code (CMSIS)
├── bsp/             # STM32 board support
├── drivers/         # Hardware drivers
├── net/             # Networking
├── tests/           # Kernel tests and main function
└── Makefile
```

## Kernel

The scheduler maintains priority-based ready queues and uses a bitmap to find the highest-priority runnable task in O(1).

Context switching is handled through the Cortex-M exception mechanism. PendSV saves and restores the software-saved register state while the exception return mechanism restores the remaining CPU state.

Synchronization primitives use interrupt masking where necessary to protect shared kernel state.

## Ethernet

The Ethernet driver interfaces directly with the STM32 MAC and DMA hardware.

It implements:

* RX/TX descriptor rings
* DMA ownership tracking
* Zero-copy RX buffers
* Data-cache maintenance on Cortex-M7
* ARP
* More to come

The M7 implementation explicitly handles cache coherency between the CPU and Ethernet DMA.

## Hardware

Currently supported:

| Board              | MCU         | Core      |
| ------------------ | ----------- | --------- |
| STM32L476RG Nucleo | STM32L476RG | Cortex-M4 |
| STM32F767ZI Nucleo | STM32F767ZI | Cortex-M7 |

Architecture-specific code is kept separate from the core kernel to make additional Cortex-M targets easier to support.

## Toolchain

* arm-none-eabi-gcc
* GNU Make
* OpenOCD
* GDB
* CMSIS

The kernel does not use an existing RTOS or vendor RTOS framework.

## Roadmap

* [ ] Kernel timers
* [ ] MPU support
* [ ] Memory protection / `MemManage`
* [ ] Flash-based application loading
* [ ] Expanded networking stack
* [ ] Additional Cortex-M targets

## Motivation

This project started as an effort to understand how an RTOS actually works at the hardware boundary. It has since expanded into scheduler, synchronization, interrupt, DMA, networking, and cache-coherency work.

Most of the kernel is written in C, with ARM assembly used where direct control of the processor is required.
