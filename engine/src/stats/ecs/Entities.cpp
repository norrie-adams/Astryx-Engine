#include "scene/Registry.hpp"
#include "stats/ecs/Entities.hpp"

ECSStats ecsStats;

void clearECSStats() {
    ecsStats.entityCount = 0;
}