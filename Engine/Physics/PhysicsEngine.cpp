#include "PhysicsEngine.h"
#include "PhysicsComponent.h"
#include "GameObject.h"
#include "GJK.h"
#include "Solver/ImpulseSolver.h"
#include "EPA.h"

#include <cassert>
#include <vector>


namespace ChaosEngine {
    PhysicsEngine* PhysicsEngine::_instance = nullptr;

    PhysicsEngine::PhysicsEngine()
    {
        assert(_instance == nullptr && " Only one instance of ChaosEngine::Engine allowed!");
        _instance = this;

        _gjk = std::make_shared<GJK>();
        _epa = std::make_shared<EPA>();
    }

    PhysicsEngine::~PhysicsEngine()
    {
    }

    void PhysicsEngine::addPhysicsObject(PhysicsComponent* obj)
    {
        _physObjContainer.push_back(obj);
    }

    void PhysicsEngine::removePhysicsObject(PhysicsComponent* obj)
    {
        auto it = std::find(_physObjContainer.begin(), _physObjContainer.end(), obj);

        if (it != _physObjContainer.end()) {
            _physObjContainer.erase(it);
        }
    }
  
    void PhysicsEngine::step(float deltaTime)
    {
        if (_physObjContainer.empty()) return;

        for (int i = 0; i < _physObjContainer.size(); i++) {
            _physObjContainer[i]->updateVelocity(deltaTime);
        }

        for (int i = 0; i < _physObjContainer.size() - 1; i++) {
            auto physCompA = _physObjContainer[i];

            for (int j = i + 1; j < _physObjContainer.size(); j++) {
                auto physCompB = _physObjContainer[j];

                glm::vec2 penetrationNormal;
                float penetrationDepth;

                if (collisionDetection(physCompA, physCompB, penetrationNormal, penetrationDepth)) {
                    physCompA->callCollisionCallback(physCompB->getGameObject(), penetrationNormal);
                    physCompB->callCollisionCallback(physCompA->getGameObject(), -penetrationNormal);

                    _solver.push_back(
                        std::make_shared<ImpulseSolver>(
                            physCompA,
                            physCompB,
                            penetrationNormal,
                            penetrationDepth)
                    );
                }
            }
        }

        for (auto s : _solver){
            s->solve(deltaTime);
        }

        _solver.clear();
    }

    bool PhysicsEngine::collisionDetection(PhysicsComponent* objA, PhysicsComponent* objB, glm::vec2& penetrationNormal, float& penetrationDepth)
    {
        auto circleMeshA = dynamic_cast<CircleCollisionMesh*>(objA->getCollisionMesh());
        auto circleMeshB = dynamic_cast<CircleCollisionMesh*>(objB->getCollisionMesh());

        if (circleMeshA && circleMeshB) {

            if (circularCollisionDetection(circleMeshA, circleMeshB, penetrationNormal, penetrationDepth)) {
                return checkCollisionLayers(objA, objB);
            }
        }
        else {
            if (_gjk->collisionDetection(*objA->getCollisionMesh(), *objB->getCollisionMesh())) {

                if (!checkCollisionLayers(objA, objB)) {
                    return false;
                }

                std::vector<glm::vec2> simplex = _gjk->getSimplex();

                if (_epa->computePenetration(*objA->getCollisionMesh(), *objB->getCollisionMesh(), simplex, penetrationNormal, penetrationDepth)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool PhysicsEngine::circularCollisionDetection(CircleCollisionMesh* shapeA, CircleCollisionMesh* shapeB, glm::vec2& penetrationNormal, float& penetrationDepth)
    {
        glm::vec2 centerA = shapeA->getPosition();
        glm::vec2 centerB = shapeB->getPosition();

        float radiusA = shapeA->getRadius();
        float radiusB = shapeB->getRadius();

        float distance = glm::distance(centerA, centerB);
        float radii = radiusA + radiusB;

        if (distance >= radii) {
            return false;
        }

        penetrationDepth = radii - distance;

        if (distance == 0.f) {
            penetrationNormal = { 1.f, 0.f };
            return true;
        }

        penetrationNormal = glm::normalize(centerB - centerA);

        return true;
    }

    bool PhysicsEngine::checkCollisionLayers(PhysicsComponent* objA, PhysicsComponent* objB)
    {
        if (CollisionLayer::checkLayer(objA->collisionLayer, objB->collisionLayer))
            return true;
        
        if (objA->isTrigger)
            objA->callOverlapCallback(objB->getGameObject());
        if (objB->isTrigger)
            objB->callOverlapCallback(objA->getGameObject());

        return false;
    }

    std::vector<GameObject*> PhysicsEngine::getObjectsInCircle(glm::vec2& center, float radius)
    {
        std::vector<GameObject*> result;

        /*if (_physObjContainer.empty()) return result;

        auto circle = std::make_shared<CircleCollisionMesh>();
        circle->setRadius(radius);
        circle->setPosition(center);

        for (int i = 0; i < _physObjContainer.size() - 1; i++) {
            if (collisionDetection(circle, _physObjContainer[i]) {

                result.push_back(_physObjContainer[i]->getGameObject());
            }
        }*/

        return result;
    }
}

