#pragma once

#include "types.h"

BenchResult measureBandwidth_old(const vector<void*>& stream);
BenchResult measureBandwidth_modified(const vector<uint64_t>& stream, const vector<uint64_t>& pattern);
BenchResult measureBandwidth_all_seq(const vector<void*>& hugePagePtrs);
BenchResult measureBandwidth_wo_rk_seq(const vector<void*>& hugePagePtrs);
