#pragma once

#include "Component.h"
#include "sre/Sprite.hpp"
#include <unordered_map>
#include "picojson.h"
#include <fstream>

namespace ChaosEngine {
    class SpriteComponent : public Component {
    public:
        explicit SpriteComponent(GameObject* gameObject);
        ~SpriteComponent();

        void initialize(picojson::value& serializedData) override;

        void renderSprite(sre::SpriteBatch::SpriteBatchBuilder &spriteBatchBuilder) override;

        void SetSprite(sre::Sprite& sprite) { Sprite = sprite; };
        const sre::Sprite GetSprite() { return Sprite; };

        void SetupSprite();

        void SetScale(const glm::vec2& newScale) { Sprite.setScale(newScale); }
        const glm::vec2& GetScale() { return Sprite.getScale(); }

        void SetSpriteVisibility(bool visible);

        std::string spritePath;
        std::string spriteName;
        picojson::array spriteScale;

        static std::vector<SpriteComponent*> SpriteComponent::spriteComponentList;

        // Animation frames
        struct AnimationFrame {
            std::string fileName;		// the name of the frame
            glm::ivec4 rect;			// the frame as (x, y, w, h) based on the json
            int duration;				// in miliseconds
        };

        // Animation
        struct Animation {
            std::string name;						// name of animation
            std::vector<AnimationFrame> frames;		// all frames for the animation
            bool loop;								// boolean for looping the animation
            std::string currAnim;
        };

        std::unordered_map<std::string, Animation> LoadAnimationsFromJSON(const std::string& filepath) {
            std::unordered_map<std::string, Animation> animations;

            std::ifstream file(filepath);
            if (!file.is_open()) {
                std::cerr << "Could not open the file!" << std::endl;
                return animations;
            }

            picojson::value json;
            file >> json;

            auto frames = json.get("frames").get<picojson::array>();
            for (const auto& frameData : frames) {
                auto frameObj = frameData.get<picojson::object>();

                std::string filename = frameObj["filename"].get<std::string>();
                std::string animationName = filename.substr(0, filename.find('_'));

                auto frameRect = frameObj["frame"].get<picojson::object>();
                glm::ivec4 rect = {
                    static_cast<int>(frameRect["x"].get<double>()),
                    static_cast<int>(frameRect["y"].get<double>()),
                    static_cast<int>(frameRect["w"].get<double>()),
                    static_cast<int>(frameRect["h"].get<double>())
                };

                int duration = static_cast<int>(frameObj["duration"].get<double>());

                AnimationFrame frame{ filename, rect, duration };
                animations[animationName].name = animationName;
                animations[animationName].frames.push_back(frame);
            }
            //LOG_INFO("THIS IS ANIMATION: %f", animations["playerIdle"]);
            /*std::cout << "animation name: " << animations["playerIdle"].name << std::endl;
            std::cout << "animation size: " << animations["playerIdle"].frames.size() << "\n" << std::endl;
            std::cout << "animation name: " << animations["playerWalk"].name << std::endl;
            std::cout << "animation size: " << animations["playerWalk"].frames.size() << "\n" << std::endl;
            std::cout << "animation name: " << animations["enemyIdle"].name << std::endl;
            std::cout << "animation size: " << animations["enemyIdle"].frames.size() << "\n" << std::endl;
            std::cout << "animation name: " << animations["enemyWalk"].name << std::endl;
            std::cout << "animation size: " << animations["enemyWalk"].frames.size() << "\n" << std::endl;*/

            return animations;
        }

    protected:
        sre::Sprite Sprite;
    };
}