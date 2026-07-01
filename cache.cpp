#include "cache.h"

// ═══════════════════════════════════════════════════════════
//  cache.cpp — Core simulator logic
// ═══════════════════════════════════════════════════════════

CacheSimulator::CacheSimulator(CacheConfig cfg) : cfg(cfg)
{
  numBlocks = cfg.cacheSize / cfg.blockSize;

  if (cfg.mapType == DIRECT_MAPPED)
    cfg.ways = 1;
  if (cfg.mapType == FULLY_ASSOCIATIVE)
    cfg.ways = numBlocks;

  numSets = numBlocks / cfg.ways;
  cache.resize(numSets);
}

// ── address breakdown ────────────────────────────────────────
//  address → block address → set index + tag
void CacheSimulator::access(int address)
{
  int blockAddr = address / cfg.blockSize;
  int setIdx = blockAddr % numSets;
  int tag = blockAddr / numSets;

  stats.total++;

  if (cfg.policy == LRU)
    accessLRU(setIdx, tag);
  else
    accessFIFO(setIdx, tag);
}

// ── LRU policy ───────────────────────────────────────────────
void CacheSimulator::accessLRU(int setIdx, int tag)
{
  CacheSet &s = cache[setIdx];

  if (s.tagMap.count(tag))
  {
    // HIT — move to front (most recently used)
    stats.hits++;
    s.order.erase(s.tagMap[tag]);
    s.order.push_front(tag);
    s.tagMap[tag] = s.order.begin();
  }
  else
  {
    // MISS — evict LRU (back) if full, insert at front
    stats.misses++;
    if ((int)s.order.size() == cfg.ways)
      evict(s);
    insert(s, tag);
  }
}

// ── FIFO policy ──────────────────────────────────────────────
void CacheSimulator::accessFIFO(int setIdx, int tag)
{
  CacheSet &s = cache[setIdx];

  if (s.tagMap.count(tag))
  {
    // HIT — no reordering in FIFO
    stats.hits++;
  }
  else
  {
    // MISS — evict oldest (back), insert at front
    stats.misses++;
    if ((int)s.order.size() == cfg.ways)
      evict(s);
    insert(s, tag);
  }
}

// ── helpers ──────────────────────────────────────────────────
void CacheSimulator::evict(CacheSet &s)
{
  int evicted = s.order.back();
  s.order.pop_back();
  s.tagMap.erase(evicted);
}

void CacheSimulator::insert(CacheSet &s, int tag)
{
  s.order.push_front(tag);
  s.tagMap[tag] = s.order.begin();
}

void CacheSimulator::reset()
{
  stats = Stats();
  for (auto &s : cache)
  {
    s.order.clear();
    s.tagMap.clear();
  }
}

// ── print stats ───────────────────────────────────────────────
void CacheSimulator::printStats(const string &label) const
{
  double amat = stats.amat(cfg.hitTime, cfg.missPenalty);
  string policyStr = (cfg.policy == LRU) ? "LRU" : "FIFO";
  string mapStr;
  if (cfg.mapType == DIRECT_MAPPED)
    mapStr = "Direct-Mapped";
  else if (cfg.mapType == FULLY_ASSOCIATIVE)
    mapStr = "Fully Associative";
  else
    mapStr = to_string(cfg.ways) + "-Way Set Associative";

  cout << "\n╔══════════════════════════════════════════════╗" << endl;
  cout << "║  " << left << setw(44) << label << "║" << endl;
  cout << "╠══════════════════════════════════════════════╣" << endl;
  cout << "║  Config : " << setw(35) << (mapStr + " | " + policyStr) << "║" << endl;
  cout << "║  Cache  : " << setw(35) << (to_string(cfg.cacheSize) + "B | Block " + to_string(cfg.blockSize) + "B | " + to_string(numSets) + " sets") << "║" << endl;
  cout << "╠══════════════════════════════════════════════╣" << endl;
  cout << "║  Accesses : " << setw(33) << stats.total << "║" << endl;
  cout << "║  Hits     : " << setw(33) << stats.hits << "║" << endl;
  cout << "║  Misses   : " << setw(33) << stats.misses << "║" << endl;
  cout << fixed << setprecision(2);
  cout << "║  Hit Rate : " << setw(32) << (to_string((int)stats.hitRate()) + "." + to_string((int)((stats.hitRate() - (int)stats.hitRate()) * 100)) + "%") << "║" << endl;
  cout << "║  Miss Rate: " << setw(32) << (to_string((int)stats.missRate()) + "." + to_string((int)((stats.missRate() - (int)stats.missRate()) * 100)) + "%") << "║" << endl;
  cout << "║  AMAT     : " << setw(30) << amat << " cycles ║" << endl;
  cout << "╚══════════════════════════════════════════════╝" << endl;
}