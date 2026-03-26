#pragma once

#include "types.h"

// Simple stream creators
vector<uint64_t> createRowHitStream(int row_stride, int col_stride);
vector<uint64_t> createRowMissStream(int row_stride);

// Vector-based stream creators
vector<void*> createRowHitStreamUseVectors(const vector<vector<int>>& targets);
vector<void*> createRowMissStreamUseVectors(const vector<vector<int>>& targets);

// Pattern generators
vector<uint64_t> getPatternsAll();
vector<uint64_t> getPatternsWithoutRank();
pair<vector<uint64_t>,vector<int>> getPatternsRowHit(int nch, int nslot, int nsc, int nrk, int nbg, int nba);
pair<vector<uint64_t>,int> getPatternsRowMiss(int nch, int nslot, int nsc, int nrk, int nbg, int nba);
pair<vector<uint64_t>,vector<int>> getPatternsRowHitUseVectors(vector<vector<int>> targets);
pair<vector<uint64_t>,int> getPatternsRowMissUseVectors(vector<vector<int>> targets);

// System interleaved stream creators
void createSystemInterleavedStream(vector<void*>& outStream);
void createSystemInterleavedStream_RowMiss(vector<void*>& outStream);


pair<vector<uint64_t>,int> getPatternsRowMiss_test(int nch, int nslot, int nsc, int nrk, int nbg, int nba, int col_stride = 1);
vector<uint64_t> createRowMissStream_test(int row_stride, int col_stride);
