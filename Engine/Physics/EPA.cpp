#include "EPA.h"
#include <limits>
#include <algorithm>

namespace ChaosEngine {
    bool EPA::computePenetration(const CollisionMesh& colliderA, const CollisionMesh& colliderB,
        std::vector<glm::vec2>& simplex, glm::vec2& penetrationNormal, float& penetrationDepth) {
        const float epsilon = 0.001f;
        const int maxIterations = 50;

        std::vector<glm::vec2> polytope = simplex;

        for (int iteration = 0; iteration < maxIterations; ++iteration) {
            Edge closestEdge = findClosestEdge(polytope);

            glm::vec2 newPoint = colliderA.findFurthestPoint(closestEdge.normal) -
                colliderB.findFurthestPoint(-closestEdge.normal);

            float distance = glm::dot(newPoint, closestEdge.normal);
            if (distance - closestEdge.distance < epsilon) {
                // Termination condition met
                penetrationNormal = closestEdge.normal;
                penetrationDepth = closestEdge.distance;
                return true;
            }

            polytope.insert(polytope.begin() + closestEdge.indexB, newPoint);
        }

        return false;
    }

    EPA::Edge EPA::findClosestEdge(const std::vector<glm::vec2>& polytope) {
        Edge closestEdge;
        closestEdge.distance = std::numeric_limits<float>::max();

        for (size_t i = 0; i < polytope.size(); ++i) {
            int next = (i + 1) % polytope.size();

            glm::vec2 edge = polytope[next] - polytope[i];

            glm::vec2 normal(-edge.y, edge.x);
            normal = glm::normalize(normal);

            float distance = glm::dot(normal, polytope[i]);

            if (distance < closestEdge.distance) {
                closestEdge = { normal, distance, static_cast<int>(i), static_cast<int>(next) };
            }
        }

        return closestEdge;
    }
}
