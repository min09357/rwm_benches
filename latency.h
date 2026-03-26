#pragma once

#include "types.h"

// Latency measurement primitives
uint64_t latency_single(void* addr1, void* addr2, int iterations);
uint64_t latency_pair(void* addr1, void* addr2, int iterations);
uint64_t latency_pair_wr(void* addr1, void* addr2, int iterations);
uint64_t latency_burst(const vector<void*>& setA, const vector<void*>& setB, int iterations);
uint64_t latency_burst_2(const vector<void*>& addrs, int iterations);

// Output helpers
void print_latency_verbose(double cycles, int iterations, int i, pair<void*, void*> pr);
void print_latency_burst_verbose(double cycles, int iterations, int i, vector<void*> addrs1, vector<void*> addrs2);
void print_latency_burst_2_verbose(double cycles, int iterations, int i, vector<void*> addrs);
