#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <vector>

using namespace geode::prelude;
struct MacroInput {
    int frame;
    int button;
    bool player1;
    bool pressed;
};

static std::vector<MacroInput> g_inputs;
static bool g_isRecording = false;
static int g_currentFrame = 0;
static int g_frameStep = 1;

class $modify(FrameCounter, PlayLayer) {
    struct Fields {
        int frame = 0;
        float elapsed = 0.f;
        int fpsFrames = 0;
        int fps = 0;
        Ref<CCLabelBMFont> label;
        Ref<CCMenu> panel;

    };
void onPanelToggle(CCObject*) {
    if (m_fields->panel) {
        m_fields->panel->setVisible(
            !m_fields->panel->isVisible()
        );
    }
}
void onFrameStep(CCObject* sender) {
    auto button = static_cast<CCMenuItemSpriteExtra*>(sender);

    g_frameStep = button->getTag();

    log::info("Frame step set to: {}", g_frameStep);
}
void onRecordToggle(CCObject* sender) {
    g_isRecording = !g_isRecording;

    auto button = static_cast<CCMenuItemSpriteExtra*>(sender);

    if (g_isRecording) {
        g_inputs.clear();
        g_currentFrame = 0;
        button->setNormalImage(ButtonSprite::create("STOP"));
        log::info("Macro recording started!");
    }
    else {
        button->setNormalImage(ButtonSprite::create("REC"));
        log::info("Macro recording stopped!");
    }
}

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
auto menu = CCMenu::create();
menu->setTouchEnabled(true);
menu->setID("macro-floating-menu");
        
auto button = CCMenuItemSpriteExtra::create(
    ButtonSprite::create("MENU"),
    this,
    menu_selector(FrameCounter::onPanelToggle)
);

menu->addChild(button);
        button->setID("macro-floating-button");
            menu->setZOrder(1001);
menu->setPosition({
    60.f,
    CCDirector::get()->getWinSize().height - 55.f
});

    auto panel = CCMenu::create();
panel->setTouchEnabled(true);

auto recordButton = CCMenuItemSpriteExtra::create(
    ButtonSprite::create("REC"),
    this,
    menu_selector(FrameCounter::onRecordToggle)
);

recordButton->setPosition({0.f, 0.f});
panel->addChild(recordButton);

panel->setPosition({
    CCDirector::get()->getWinSize().width / 2,
    CCDirector::get()->getWinSize().height / 2
});

this->addChild(panel, 1002);
panel->setVisible(false);

m_fields->panel = panel;
this->addChild(menu);
        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);

        m_fields->frame++;
        g_currentFrame = m_fields->frame;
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
        if (g_isRecording) {
    g_inputs.push_back({
        g_currentFrame,
        button,
        isPlayer1,
        down
    });
}

        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};
