#include "latency.h"
#include "utils.h"


uint64_t latency_single(void* addr1, void* addr2, int iterations) {
    uint64_t total_cycles = 0;
    for (int i = 0; i < iterations; i++) {
        _mm_clflush(addr1);
        _mm_mfence();
        uint64_t start =  __rdtsc();
        *(volatile uint64_t*)addr1;
        _mm_lfence();
        uint64_t end = __rdtsc();
        _mm_mfence();

        // to precharge addr1's row
        _mm_clflush(addr2);
        _mm_mfence();
        *(volatile uint64_t*)addr2;
        _mm_lfence();

        total_cycles += (end - start);
    }
    return total_cycles;
}

uint64_t latency_pair(void* addr1, void* addr2, int iterations) {
    uint64_t total_cycles = 0;
    for (int i = 0; i < iterations; i++) {
        _mm_clflush(addr1);
        _mm_clflush(addr2);
        _mm_mfence();
        uint64_t start =  __rdtsc();
        *(volatile uint64_t*)addr1;
        *(volatile uint64_t*)addr2;
        _mm_lfence();
        uint64_t end = __rdtsc();
        total_cycles += (end - start);
    }
    return total_cycles;
}


uint64_t latency_pair_wr(void* addr1, void* addr2, int iterations) {
    uint64_t total_cycles = 0;
    for (int i = 0; i < iterations; i++) {
        _mm_clflush(addr1);
        _mm_clflush(addr2);
        _mm_mfence();
        uint64_t start = __rdtsc();
        *(volatile uint64_t*)addr1 = i;
        *(volatile uint64_t*)addr2 = i;
        _mm_sfence();
        uint64_t end = __rdtsc();
        total_cycles += (end - start);
    }
    return total_cycles;
}

uint64_t latency_burst(const vector<void*>& setA, const vector<void*>& setB, int iterations) {
    size_t n = setA.size();
    uint64_t total_cycles = 0;

    for (int i = 0; i < iterations; i++) {
        for (void* p : setA) _mm_clflush(p);
        for (void* p : setB) _mm_clflush(p);
        _mm_mfence();

        uint64_t start = __rdtsc();
        if (n == 4) {
            *(volatile uint64_t*)setA[0]; *(volatile uint64_t*)setB[0];
            *(volatile uint64_t*)setA[1]; *(volatile uint64_t*)setB[1];
            *(volatile uint64_t*)setA[2]; *(volatile uint64_t*)setB[2];
            *(volatile uint64_t*)setA[3]; *(volatile uint64_t*)setB[3];
        } else {
            for (size_t k = 0; k < n; k++) {
                *(volatile uint64_t*)setA[k];
                *(volatile uint64_t*)setB[k];
            }
        }
        _mm_lfence();
        uint64_t end = __rdtsc();
        total_cycles += (end - start);
    }
    return total_cycles;
}

uint64_t latency_burst_2(const vector<void*>& addrs, int iterations) {
    uint64_t total_cycles = 0;

    for (int i = 0; i < iterations; i++) {
        for (void* p : addrs) _mm_clflush(p);
        _mm_mfence();

        uint64_t start = __rdtsc();
        *(volatile uint64_t*)addrs[0];
        *(volatile uint64_t*)addrs[1];
        *(volatile uint64_t*)addrs[2];
        *(volatile uint64_t*)addrs[3];
        _mm_lfence();
        uint64_t end = __rdtsc();
        total_cycles += (end - start);
    }
    return total_cycles;
}


void print_latency_verbose(double cycles, int iterations, int i, pair<void*, void*> pr) {
    double ns = (double)cycles * g_config.cpu_period / iterations;
    uint64_t pAddr1 = getPhysicalAddr(pr.first);
    uint64_t pAddr2 = getPhysicalAddr(pr.second);
    BankInfo b1 = getBankFromPhysicalAddr(pAddr1);
    BankInfo b2 = getBankFromPhysicalAddr(pAddr2);

    cout << "  Pair " << i << ": " << ns << " ns" << endl;
    cout << "    - A: " << pr.first << " (Phys: 0x" << hex << pAddr1 << dec
            << " | CH:" << b1.ch << " SC:" << b1.sc << " slot:" << b1.slot << " RK:" << b1.rk
            << " BG:" << b1.bg << " B:" << b1.bank << " R:" << b1.row << " C:" << b1.col << ")" << endl;

    cout << "    - B: " << pr.second << " (Phys: 0x" << hex << pAddr2 << dec
            << " | CH:" << b2.ch << " SC:" << b2.sc << " slot:" << b2.slot << " RK:" << b2.rk
            << " BG:" << b2.bg << " B:" << b2.bank << " R:" << b2.row << " C:" << b2.col << ")" << endl;
}


void print_latency_burst_verbose(double cycles, int iterations, int i, vector<void*> addrs1, vector<void*> addrs2) {
    double ns = (double)cycles * g_config.cpu_period / iterations;

    cout << "  Pair " << i << ": " << ns << " ns" << endl;
    for (int j = 0; j < addrs1.size(); j++){
        uint64_t pAddr1 = getPhysicalAddr(addrs1[j]);
        BankInfo b1 = getBankFromPhysicalAddr(pAddr1);
        cout << "    - A" << j
             << " | CH:" << b1.ch << " SC:" << b1.sc << " slot:" << b1.slot << " RK:" << b1.rk
             << " BG:" << b1.bg << " B:" << b1.bank << " R:" << b1.row << " C:" << b1.col << ")";
    }

    cout << endl;

    for (int j = 0; j < addrs2.size(); j++){
        uint64_t pAddr2 = getPhysicalAddr(addrs2[j]);
        BankInfo b2 = getBankFromPhysicalAddr(pAddr2);
        cout << "    - B" << j
             << " | CH:" << b2.ch << " SC:" << b2.sc << " slot:" << b2.slot << " RK:" << b2.rk
             << " BG:" << b2.bg << " B:" << b2.bank << " R:" << b2.row << " C:" << b2.col << ")";
    }

    cout << endl;
}

void print_latency_burst_2_verbose(double cycles, int iterations, int i, vector<void*> addrs) {
    double ns = (double)cycles * g_config.cpu_period / iterations;

    cout << "  Pair " << i << ": " << ns << " ns" << endl;
    for (int j = 0; j < addrs.size(); j++){
        uint64_t pAddr = getPhysicalAddr(addrs[j]);
        BankInfo b1 = getBankFromPhysicalAddr(pAddr);
        cout << "    - A" << j
             << " | CH:" << b1.ch << " SC:" << b1.sc << " slot:" << b1.slot << " RK:" << b1.rk
             << " BG:" << b1.bg << " B:" << b1.bank << " R:" << b1.row << " C:" << b1.col << ")";
    }

    cout << endl;

}
