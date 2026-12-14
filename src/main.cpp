
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <vector>
#include <string>
#include <fstream>

using namespace geode::prelude;

struct MacroInput {
    int frame;
    int button;
    bool player1;
    bool pressed;
};

struct MacroInput {
    int frame;
    int button;
    bool player1;
    bool pressed;
};

class $modify(FrameCounter, PlayLayer) {
    struct Fields {
        int frame = 0;
        float elapsed = 0.f;
        int fpsFrames = 0;
        int fps = 0;

        Ref<CCLabelBMFont> label;

        std::vector<MacroInput> inputs;
        bool isRecording = false;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        m_fields->frame = 0;

        auto label = CCLabelBMFont::create(
            "Frame: 0 | FPS: 0",
            "chatFont.fnt"
        );

        if (label) {
            label->setAnchorPoint({0.f, 1.f});
            label->setScale(0.8f);
            label->setPosition({
                8.f,
                CCDirector::get()->getWinSize().height - 12.f
            });

            this->addChild(label, 1000);
            m_fields->label = label;
        }

        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        m_fields->frame++;
        m_fields->fpsFrames++;
        m_fields->elapsed += dt;

        if (m_fields->elapsed >= 1.f) {
            m_fields->fps = m_fields->fpsFrames;
            m_fields->fpsFrames = 0;
            m_fields->elapsed = 0.f;
        }

        if (m_fields->label) {
            auto text = fmt::format(
                "Frame: {} | FPS: {}",
                m_fields->frame,
                m_fields->fps
            );

            m_fields->label->setString(text.c_str());
        }
    }
};
class $modify(InputRecorder, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        auto playLayer = PlayLayer::get();

        if (playLayer == this) {
            auto fields =
                static_cast<FrameCounter*>(playLayer)->m_fields;

            if (fields->isRecording) {
                fields->inputs.push_back({
                    fields->frame,
                    button,
                    isPlayer1,
                    down
                });
            }
        }

        GJBaseGameLayer::handleButton(
            down, button, isPlayer1
        );
    }
};
