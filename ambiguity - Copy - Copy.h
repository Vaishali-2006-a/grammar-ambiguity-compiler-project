#ifndef AMBIGUITY_H
#define AMBIGUITY_H

#include "grammar.h"
#include "first_follow.h"
#include "ll1_table.h"
#include <string>
#include <vector>

// ─────────────────────────────────────────────
// Ambiguity / Conflict Detection
// ─────────────────────────────────────────────
// Ambiguity in a CFG means that some string can be derived in two or
// more distinct parse trees (leftmost derivations).  Deciding general
// ambiguity is undecidable, but we can detect SUFFICIENT CONDITIONS:
//
//   1. First/First conflict:
//      Two alternatives A -> α | β for the same NT such that
//      FIRST(α) ∩ FIRST(β) ≠ ∅
//
//   2. First/Follow conflict:
//      An alternative A -> α where ε ∈ FIRST(α), and
//      FIRST(α) ∩ FOLLOW(A) ≠ ∅   (for the non-ε symbols)
//
//   3. LL(1) table conflict (cell with > 1 entry)
//      Caught by the LL1Table module.
// ─────────────────────────────────────────────

struct Conflict {
    std::string nonTerminal;
    std::string type;       // "First/First" or "First/Follow"
    std::string detail;     // human-readable description
};

class Ambiguity {
public:
    // Detect all conflicts and return them
    static std::vector<Conflict> detect(const Grammar& g, const FirstFollow& ff);

    // Print a formatted report
    static void report(const Grammar& g, const FirstFollow& ff,
                       const LL1Table& tbl);
};

#endif // AMBIGUITY_H
