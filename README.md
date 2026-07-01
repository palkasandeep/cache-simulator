# Cache Simulator in C++

A configurable CPU cache simulator implementing **LRU** and **FIFO** replacement policies across **Direct-Mapped**, **Set-Associative**, and **Fully Associative** cache architectures — with hit/miss tracking and **AMAT** (Average Memory Access Time) calculation.

Built as a hands-on demonstration of computer architecture concepts including memory hierarchy, cache mapping, replacement policies, and locality of reference.

---

## Features

- **3 Mapping Types**: Direct-Mapped | N-Way Set-Associative | Fully Associative
- **2 Replacement Policies**: LRU (Least Recently Used) | FIFO (First In First Out)
- **Performance Metrics**: Hit Rate, Miss Rate, AMAT
- **6 Test Scenarios**:
  - Sequential access (temporal locality)
  - Thrashing / cache conflict
  - Perfect temporal locality
  - LRU vs FIFO comparison
  - Direct-Mapped vs Set-Associative
  - Spatial locality

---

## Build & Run

```bash
# Compile
g++ -o cache main.cpp cache.cpp

# Run
./cache
```

Requires: `g++ (GCC)` with C++11 or later.

---

## Sample Output

```
╔══════════════════════════════════════════════╗
║  TEST: Sequential Access (Temporal Locality) ║
╚══════════════════════════════════════════════╝

╔══════════════════════════════════════════════╗
║  Sequential — 4-Way LRU                      ║
╠══════════════════════════════════════════════╣
║  Config : 4-Way Set Associative | LRU        ║
║  Cache  : 1024B | Block 16B | 16 sets        ║
╠══════════════════════════════════════════════╣
║  Accesses : 40                               ║
║  Hits     : 32                               ║
║  Misses   : 8                                ║
║  Hit Rate : 80.00%                           ║
║  Miss Rate: 20.00%                           ║
║  AMAT     : 21.00 cycles                     ║
╚══════════════════════════════════════════════╝
```

---

## Architecture Concepts Demonstrated

| Concept | Where Demonstrated |
|---|---|
| Cache sets, ways, tags | `CacheSimulator::access()` — address → set + tag |
| LRU replacement | `accessLRU()` — doubly linked list + hash map (O(1)) |
| FIFO replacement | `accessFIFO()` — no reorder on hit |
| Temporal locality | Test 1, Test 3 — repeated access = high hit rate |
| Spatial locality | Test 6 — nearby bytes share a cache block |
| Conflict misses | Test 5 — direct-mapped vs set-associative |
| AMAT formula | `Stats::amat()` — Hit Time + MissRate × Miss Penalty |

---

## AMAT Formula

```
AMAT = Hit Time + (Miss Rate × Miss Penalty)
     = 1 cycle + (Miss Rate × 100 cycles)
```

A perfect cache (all hits) → AMAT = 1 cycle.  
A cache with 100% miss rate → AMAT = 101 cycles.

---

## Configuration

Edit these values in `main.cpp` to simulate different cache designs:

```cpp
CacheConfig cfg = {
    .cacheSize   = 1024,   // total cache size in bytes
    .blockSize   = 16,     // bytes per block
    .ways        = 4,      // associativity
    .policy      = LRU,    // LRU or FIFO
    .mapType     = SET_ASSOCIATIVE,
    .hitTime     = 1.0,    // cycles
    .missPenalty = 100.0   // cycles
};
```

---

## Author

**Palka Sandeep** — B.Tech CSE, JNTUH Hyderabad (2026)  
palkasandeep23@gmail.com
