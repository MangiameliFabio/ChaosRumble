#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "Physics/CollisionMesh/CollisionMesh.h"

namespace ChaosEngine {
    class EPA {
    public:
        struct Edge {
            glm::vec2 normal;
            float distance;
            int indexA;
            int indexB;
        };

        bool computePenetration(const CollisionMesh& colliderA, const CollisionMesh& colliderB,
            std::vector<glm::vec2>& simplex, glm::vec2& penetrationNormal, float& penetrationDepth);

    private:
        Edge findClosestEdge(const std::vector<glm::vec2>& polytope);
    };
}
