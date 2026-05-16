#include "GJK.h"

#include "Physics/CollisionMesh/CollisionMesh.h"

namespace ChaosEngine {
    bool GJK::collisionDetection(const CollisionMesh& colliderA, const CollisionMesh& colliderB)
    {
        _currentSimplex.clear();

        glm::vec2 direction = colliderA.getPosition() - colliderB.getPosition();
        if (glm::length(direction) == 0) direction = glm::vec2(1, 0);

        std::vector<glm::vec2> simplex;
        simplex.push_back(support(colliderA, colliderB, direction));

        direction = -simplex.back();

        int maxIterations = 0;

        while (true) {
            if (maxIterations > 100) {
                return false;
            }
            maxIterations += 1;

            glm::vec2 newPoint = support(colliderA, colliderB, direction);

            if (glm::dot(newPoint, direction) <= 0.f) {
                return false; // No collision
            }

            simplex.push_back(newPoint);
            if (handleSimplex(simplex, direction)) {
                _currentSimplex = simplex;
                return true; // Collision detected
            }
        }
    }

    bool GJK::handleSimplex(std::vector<glm::vec2>& simplex, glm::vec2& direction)
    {
        glm::vec2 a = simplex.back(); //New added point
        glm::vec2 ao = -a; // Directional vector from point A to origin

        if (simplex.size() > 2) {
            glm::vec2 b = simplex[1];
            glm::vec2 c = simplex[0];

            glm::vec2 ab = b - a;
            glm::vec2 ac = c - a;

            glm::vec2 acDir = getOutwardPerpendicular(a, c, b);
            glm::vec2 abDir = getOutwardPerpendicular(a, b, c);

            if (glm::dot(acDir, ao) > 0.f) {
                if (glm::dot(ac, ao) > 0.f) {
                    auto direction3 = glm::cross(glm::cross(glm::vec3(ac.x, ac.y, 0), glm::vec3(ao.x, ao.y, 0)), glm::vec3(ac.x, ac.y, 0)); //Get the direction which is perpendicular to the edge AB and goes through the origin
                    direction.x = direction3.x;
                    direction.y = direction3.y;

                    simplex = { a, c };
                }
                else {
                    if (glm::dot(ab, ao) > 0.f) { //Check if ->AB is in the direction of the origin
                        auto direction3 = glm::cross(glm::cross(glm::vec3(ab.x, ab.y, 0), glm::vec3(ao.x, ao.y, 0)), glm::vec3(ab.x, ab.y, 0)); //Get the direction which is perpendicular to the edge AB and goes through the origin
                        direction.x = direction3.x;
                        direction.y = direction3.y;

                        simplex = { a, b };
                    }
                    else {
                        direction = -a;

                        simplex = { a };
                    }
                }
            }
            else {
                if (glm::dot(acDir, ao) > 0.f) {
                    if (glm::dot(ab, ao) > 0.f) { //Check if ->AB is in the direction of the origin
                        auto direction3 = glm::cross(glm::cross(glm::vec3(ab.x, ab.y, 0), glm::vec3(ao.x, ao.y, 0)), glm::vec3(ab.x, ab.y, 0)); //Get the direction which is perpendicular to the edge AB and goes through the origin
                        direction.x = direction3.x;
                        direction.y = direction3.y;

                        simplex = { a, b };
                    }
                    else {
                        direction = -a;

                        simplex = { a };
                    }
                }
                else {
                    return true;
                }
            }
        }
        else {
            glm::vec2 b = simplex[0];
            glm::vec2 ab = b - a;

            if (glm::dot(ab, ao) > 0.f) { //Check if ->AB is in the direction of the origin
                auto direction3 = glm::cross(glm::cross(glm::vec3(ab.x, ab.y, 0), glm::vec3(ao.x, ao.y, 0)), glm::vec3(ab.x, ab.y, 0)); //Get the direction which is perpendicular to the edge AB and goes through the origin
                direction.x = direction3.x;
                direction.y = direction3.y;

                simplex = { a, b };
            }
            else {
                direction = -a;

                simplex = { a };
            }
        }

        return false;
    }

    glm::vec2 GJK::support(const CollisionMesh& colliderA, const CollisionMesh& colliderB, glm::vec2& direction)
    {
        glm::vec2 p1 = colliderA.findFurthestPoint(direction);
        glm::vec2 p2 = colliderB.findFurthestPoint(-direction);
        return p1 - p2;
    }

    glm::vec2 GJK::getOutwardPerpendicular(const glm::vec2& A, const glm::vec2& B, const glm::vec2& C)
    {
        glm::vec2 AB = B - A;
        glm::vec2 BC = C - B;

        glm::vec2 perpendicularAB(AB.y, -AB.x);

        float dot = glm::dot(BC, perpendicularAB);

        if (dot > 0) {
            perpendicularAB = -perpendicularAB; // Reverse direction if pointing inward
        }
        return perpendicularAB;
    }
}
