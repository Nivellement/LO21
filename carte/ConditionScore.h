#ifndef CONDITIONSCORE_H
#define CONDITIONSCORE_H

#include <cstddef>
//#include "plateau.h"
#include <vector>

namespace Codex {

class Condition {
private:
    std::vector<RessourceType> ressources;
    std::vector<Objet> objects;
public:
    Condition(const std::vector<RessourceType>& r, const std::vector<Objet>& o) : ressources(r), objects(o) {};
    const std::vector<RessourceType>& getRessources() const { return ressources; }
    const std::vector<Objet>& getObjects() const { return objects; }
};

class ConditionScore : public Condition {
private:
    size_t score;
public:
    ConditionScore(const std::vector<RessourceType>& r, const std::vector<Objet>& o, const size_t& s) : Condition(r, o), score(s) {};
    virtual ~ConditionScore() = default;

    //virtual std::size_t calculer(const Plateau& p) const;
};

}

#endif
