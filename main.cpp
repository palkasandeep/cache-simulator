#include "cache.h"

// â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
//  main.cpp â€” Test scenarios for Cache Simulator
//
//  Tests:
//   1. Sequential access        â†’ best case (high hit rate)
//   2. Random/thrashing access  â†’ worst case (low hit rate)
//   3. Repeated access          â†’ perfect cache (all hits)
//   4. LRU vs FIFO comparison   â†’ policy difference demo
//   5. Direct-Map vs Set-Assoc  â†’ mapping difference demo
//   6. Locality of reference    â†’ spatial + temporal demo
// â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•

void printHeader(const string &title)
{
  cout << "\n\n";
  cout << "â•”â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•—" << endl;
  cout << "â•‘  TEST: " << left << setw(39) << title << "â•‘" << endl;
  cout << "â•šâ•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•" << endl;
}

int main()
{
  cout << "\n";
  cout << "â•”â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•—" << endl;
  cout << "â•‘       CACHE SIMULATOR  â€”  Palka Sandeep      â•‘" << endl;
  cout << "â•‘   Set-Associative | LRU & FIFO | AMAT Calc   â•‘" << endl;
  cout << "â•šâ•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•" << endl;

  // â”€â”€ Base config: 1KB cache, 16B blocks, 4-way LRU â”€â”€â”€â”€â”€â”€â”€â”€
  CacheConfig baseCfg = {
      .cacheSize = 1024,
      .blockSize = 16,
      .ways = 4,
      .policy = LRU,
      .mapType = SET_ASSOCIATIVE,
      .hitTime = 1.0,
      .missPenalty = 100.0};

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  TEST 1: Sequential Access Pattern
  //  Each address accessed 5Ã— â†’ after first pass all hits
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  printHeader("Sequential Access (Temporal Locality)");
  CacheSimulator sim1(baseCfg);
  vector<int> seqAddrs = {0, 16, 32, 48, 64, 80, 96, 112};
  for (int round = 0; round < 5; round++)
    for (int addr : seqAddrs)
      sim1.access(addr);
  sim1.printStats("Sequential â€” 4-Way LRU");

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  TEST 2: Thrashing (Cache Conflict)
  //  Addresses map to same sets â†’ constant eviction
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  printHeader("Thrashing / Cache Conflict");
  CacheSimulator sim2(baseCfg);
  // These addresses all map to set 0 â†’ evict each other
  vector<int> thrashAddrs = {0, 256, 512, 768, 1024, 1280};
  for (int round = 0; round < 5; round++)
    for (int addr : thrashAddrs)
      sim2.access(addr);
  sim2.printStats("Thrashing â€” 4-Way LRU");

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  TEST 3: Perfect Locality (same address repeated)
  //  All accesses after first = hits â†’ AMAT â‰ˆ hit time
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  printHeader("Perfect Temporal Locality");
  CacheSimulator sim3(baseCfg);
  for (int i = 0; i < 20; i++)
    sim3.access(100);
  sim3.printStats("Repeated Access â€” 4-Way LRU");

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  TEST 4: LRU vs FIFO on same workload
  //  Classic case where LRU beats FIFO
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  printHeader("LRU vs FIFO Policy Comparison");

  // Workload: A B C D A B C D E â†’ with 4-way both fine
  // Workload: A B C D E A B C D E â†’ LRU reuses, FIFO evicts
  vector<int> policyTest = {
      0, 16, 32, 48,  // cold misses
      64,             // evict 0 in FIFO, evict 0 in LRU
      0,              // LRU: 0 was evicted â†’ miss; same for FIFO
      16, 32, 48, 64, // re-access
      0, 16, 32, 48   // LRU: all hits; FIFO: misses
  };

  CacheConfig lruCfg = baseCfg;
  lruCfg.policy = LRU;
  lruCfg.ways = 4;
  CacheSimulator simLRU(lruCfg);
  for (int a : policyTest)
    simLRU.access(a);
  simLRU.printStats("Same Workload â€” LRU Policy");

  CacheConfig fifoCfg = baseCfg;
  fifoCfg.policy = FIFO;
  fifoCfg.ways = 4;
  CacheSimulator simFIFO(fifoCfg);
  for (int a : policyTest)
    simFIFO.access(a);
  simFIFO.printStats("Same Workload â€” FIFO Policy");

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  TEST 5: Direct-Mapped vs 4-Way Set-Associative
  //  Shows how associativity reduces conflict misses
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  printHeader("Direct-Mapped vs Set-Associative");

  // Same thrashing workload â€” direct-mapped will suffer more
  CacheConfig dmCfg = baseCfg;
  dmCfg.mapType = DIRECT_MAPPED;
  CacheSimulator simDM(dmCfg);
  for (int round = 0; round < 5; round++)
    for (int addr : thrashAddrs)
      simDM.access(addr);
  simDM.printStats("Thrashing â€” Direct-Mapped");

  CacheSimulator simSA(baseCfg);
  for (int round = 0; round < 5; round++)
    for (int addr : thrashAddrs)
      simSA.access(addr);
  simSA.printStats("Thrashing â€” 4-Way Set-Associative");

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  TEST 6: Spatial Locality
  //  Access nearby addresses â†’ share same cache block
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  printHeader("Spatial Locality");
  CacheSimulator sim6(baseCfg);
  // Addresses 0â€“7 all fall in the same 16B block â†’ 1 miss, rest hits
  for (int addr = 0; addr < 16; addr++)
    sim6.access(addr);
  // Now access next block 16â€“31
  for (int addr = 16; addr < 32; addr++)
    sim6.access(addr);
  // Re-access all â€” should be all hits now
  for (int addr = 0; addr < 32; addr++)
    sim6.access(addr);
  sim6.printStats("Spatial Locality â€” Sequential Bytes");

  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  //  SUMMARY
  // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
  cout << "\n\n";
  cout << "â•”â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•—" << endl;
  cout << "â•‘              KEY TAKEAWAYS                   â•‘" << endl;
  cout << "â• â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•£" << endl;
  cout << "â•‘  â€¢ Sequential access = high hit rate         â•‘" << endl;
  cout << "â•‘  â€¢ Thrashing = constant evictions            â•‘" << endl;
  cout << "â•‘  â€¢ LRU outperforms FIFO on reuse patterns    â•‘" << endl;
  cout << "â•‘  â€¢ Higher associativity = fewer conflicts     â•‘" << endl;
  cout << "â•‘  â€¢ Spatial locality fills blocks efficiently  â•‘" << endl;
  cout << "â•‘  â€¢ AMAT = Hit Time + MissRate Ã— MissPenalty  â•‘" << endl;
  cout << "â•šâ•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•" << endl;
  cout << endl;

  return 0;
}