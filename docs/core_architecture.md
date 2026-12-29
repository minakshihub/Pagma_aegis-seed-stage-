# Pagma-Aegis Core Architecture

Relying on standard SQLite databases and Python event loops to route and save agent instructions causes massive computational bottlenecks. Pagma-Aegis solves this by physically separating the instruction routing from the state storage using a low-level C++ proxy.

The architecture is divided into two distinct components: the **Instruction Router** (execution control) and the **VFS State Ledger** (durability).

## 1. The Instruction Router (The Security Guard)
This layer sits between the network/LLM output and the Python application layer. It acts as a strict, deterministic firewall for agent execution.
* **Payload Scanning:** Intercepts inbound tool calls and state transitions before Python processes them.
* **Trajectory Evaluation:** Checks the instruction against the active memory cache. If the instruction is a redundant loop or exceeds permitted step limits, the Router hard-kills the socket connection.
* **Compute Smoothing:** Applies strict backpressure to inbound instructions, pacing the execution to prevent the CPU choking associated with unbounded Python `asyncio` bursts.

## 2. The VFS State Ledger (The Checkpoint Vault)
Once the Instruction Router validates and approves an instruction, it must be saved durably without blocking the execution thread. 
* **Bypassing SQLite:** Instead of traditional databases, Pagma-Aegis writes approved states to a custom Virtual File System (VFS).
* **Physical Sector Packing:** Active states undergo aggressive data compression and are packed directly into physical storage sectors. 
* **Crash Consistency:** By bypassing standard OS file system overhead, we guarantee that if the container crashes, the last valid agent state approved by the Router is physically durable on disk.
