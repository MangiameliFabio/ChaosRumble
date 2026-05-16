#include "ImpulseSolver.h"

#include "Physics/PhysicsComponent.h"
#include <Physics/PhysicsEngine.h>

namespace ChaosEngine {

    ImpulseSolver::ImpulseSolver(PhysicsComponent* objA, PhysicsComponent* objB, glm::vec2 normal, float depth) : Solver(objA, objB, normal, depth) {};

    void ImpulseSolver::solve(float deltaTime)
    {
        PhysicsComponent* staticObj = nullptr;
        PhysicsComponent* movableObj = nullptr;

        if (!_objA->movable)
            staticObj = _objA;
            movableObj = _objB;

        if (!_objB->movable) {
            if (staticObj) return; //We have a collision with two static objects, this shouldn't be possible
            staticObj = _objB;
            movableObj = _objA;
        }
        
        if (staticObj && movableObj) {
            glm::vec2 vel = movableObj->getVelocity();

            float velDotNormal = glm::dot(vel, _normal);
            glm::vec2 impulse = 2 * velDotNormal * _normal;

            if (movableObj == _objA)
                _normal = -_normal;

            movableObj->setVelocity(vel - impulse);
            movableObj->getGameObject()->setPosition(movableObj->getGameObject()->getPosition() + _normal * _depth);
        }
        else {
            glm::vec2 velA = _objA->getVelocity();
            glm::vec2 velB = _objB->getVelocity();

            float velChange = (RESTITUTION_COEFFICIENT + 1) * (glm::dot(velB, _normal) - glm::dot(velA, _normal));
            float massFactor = 1 / _objA->getMass() + 1 / _objB->getMass();

            glm::vec2 impulse = (velChange / massFactor) * _normal;

            _objA->setVelocity(velA + (impulse / _objA->getMass()));
            _objB->setVelocity(velB - (impulse / _objB->getMass()));

            _objA->getGameObject()->setPosition(_objA->getGameObject()->getPosition() + -_normal * (_depth / 2));
            _objB->getGameObject()->setPosition(_objB->getGameObject()->getPosition() + _normal * (_depth / 2));
        }
    }
}