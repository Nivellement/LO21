#ifndef CONDITIONSCORE_H
#define CONDITIONSCORE_H

#include <cstddef>
//#include "plateau.h"
#include <vector>

namespace Codex {

class Condition {
private:
    std::vector<RessourceType> ressources;
public:
    Condition(const std::vector<RessourceType>& r) : ressources(r) {};
    const std::vector<RessourceType>& getRessources() const { return ressources; }
};

class ConditionScore : public Condition {
private:
    size_t score;
public:
    ConditionScore(const std::vector<RessourceType>& r, const size_t& s) : Condition(r), score(s) {};
    virtual ~ConditionScore() = default;

    //virtual std::size_t calculer(const Plateau& p) const;
};

}

#endif
