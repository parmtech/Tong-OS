# Tong-OS original kernel research
Status: proposed experiments, not validated results or final architecture.

## Parallel tracks
1. Language: compare C, C++, Rust, Zig and ordered combinations against the existing freestanding benchmark. Use matching workloads, toolchain versions, target and safety settings. Record median, dispersion, binary sections and checksum.
2. Compiler and ABI: compare standard ABI with experimental register-passing and compact handle representations. Test direct calls, cross-language calls, batch calls and alignment. Compare GCC/LLVM optimization, LTO where compatible, and generated instruction counts. Verify interoperability and register preservation. Keep standard ABI as control.
3. Binary: compare ELF control with a compact loadable segment table, relocation encoding and symbol IDs. Measure file and loaded sizes, relocation time and lookup latency; test collision handling, bounds and corrupted input. Source character encoding affects compilation, not inherently runtime speed.
4. Memory: compare bitmap, buddy and slab/size-class allocators, and experimental hierarchical bitmap plus per-core cache. Measure allocation/free latency distributions, fragmentation, peak memory and concurrent correctness.
5. Scheduler and IPC: compare round-robin and priority queues with experimental per-core queues and bounded message rings. Measure throughput, p50/p95/p99 latency, fairness, wakeup and context-switch costs. Test overload and priority inversion.
6. Isolation and recovery: compare page-based protection and capability-checked interfaces; measure overhead and test invalid handles, fault containment and recovery. Do not trade away correctness or isolation for speed.

## Measurement contract
Use fixed workloads and seeds, warmups, multiple independent boots, randomized order, raw samples and compiler/CPU/QEMU metadata. Record wall time, virtual ticks separately, memory, image size, correctness and failure counts. Emulated ticks are not physical hardware cycles. Repeat finalists on physical x86-64 hardware, then additional targets if available. Keep controls and failures; do not discard a valid slow result. Require correctness and security gates before performance ranking. Use Pareto comparison; do not declare one universal winner without workload weights.

## Delivery sequence
A. Validate current three/four-language matrix and preserve earlier controls.
B. Build independently bootable allocator, IPC, ABI and binary-loader experiments in separate paths.
C. Integrate strongest verified candidates into competing kernel architectures, including conventional controls.
D. Run hardware tests and publish reproducible results with limitations.
No language, compiler extension, binary format or architecture is selected yet. Novelty requires prior-art review, not merely a new name.
