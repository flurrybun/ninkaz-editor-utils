#pragma once

#include <Geode/Geode.hpp>
using namespace geode::prelude;

/**
 * An invisible touch area added as a child of a CCTextInputNode.
 */
class MixedInputOverlay : public CCLayer {
public:
    static MixedInputOverlay* create(CCTextInputNode* parent);

protected:
    Ref<CCTextInputNode> m_parent;

    bool init(CCTextInputNode* parent);
    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override;
    void ccTouchMoved(CCTouch* touch, CCEvent* event) override;
    void ccTouchEnded(CCTouch* touch, CCEvent* event) override;
    void ccTouchCancelled(CCTouch* touch, CCEvent* event) override;
};
