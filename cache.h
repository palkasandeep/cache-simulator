#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <unordered_map>
#include <string>
#include <iomanip>
using namespace std;

// ═══════════════════════════════════════════════════════════
//  CACHE SIMULATOR — cache.h
//  Supports: Direct-Mapped | Set-Associative | Fully Associative
//  Policies: LRU | FIFO
//  Metrics : Hit Rate | Miss Rate | AMAT
// ═══════════════════════════════════════════════════════════

enum Policy
{
  LRU,
  FIFO
};
enum MapType
{
  DIRECT_MAPPED,
  SET_ASSOCIATIVE,
  FULLY_ASSOCIATIVE
};

// ── one cache set ────────────────────────────────────────────
struct CacheSet
{
  list<int> order; // front=MRU (LRU) or front=oldest (FIFO)
  unordered_map<int, list<int>::iterator> tagMap;
};

// ── config bundle ────────────────────────────────────────────
struct CacheConfig
{
  int cacheSize; // bytes
  int blockSize; // bytes
  int ways;      // associativity
  Policy policy;
  MapType mapType;
  double hitTime;     // cycles
  double missPenalty; // cycles
};

// ── stats bundle ─────────────────────────────────────────────
struct Stats
{
  int hits = 0;
  int misses = 0;
  int total = 0;
  double hitRate() const { return total ? 100.0 * hits / total : 0; }
  double missRate() const { return total ? 100.0 * misses / total : 0; }
  double amat(double hitTime, double missPenalty) const
  {
    return hitTime + (missRate() / 100.0) * missPenalty;
  }
};

// ── main simulator class ─────────────────────────────────────
class CacheSimulator
{
public:
  CacheSimulator(CacheConfig cfg);
  void access(int address);
  void printStats(const string &label) const;
  void reset();
  Stats getStats() const { return stats; }

private:
  CacheConfig cfg;
  int numBlocks, numSets;
  vector<CacheSet> cache;
  Stats stats;

  void accessLRU(int setIdx, int tag);
  void accessFIFO(int setIdx, int tag);
  bool findInSet(int setIdx, int tag);
  void evict(CacheSet &s);
  void insert(CacheSet &s, int tag);
};