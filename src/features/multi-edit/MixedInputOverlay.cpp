#include "MixedInputOverlay.hpp"
#include "MultiEditContext.hpp"

MixedInputOverlay* MixedInputOverlay::create(CCTextInputNode* parent) {
    auto ret = new MixedInputOverlay();
    if (ret && ret->init(parent)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool MixedInputOverlay::init(CCTextInputNode* parent) {
    if (!CCLayer::init()) return false;

    m_parent = parent;

    this->ignoreAnchorPointForPosition(false);
    this->setContentSize(parent->getContentSize());
    this->setID("mixed-input-overlay"_spr);
    this->setTouchEnabled(true);

    return true;
}

void MixedInputOverlay::registerWithTouchDispatcher() {
    // touch me please
    CCTouchDispatcher::get()->addTargetedDelegate(this, 0, true);
}

bool MixedInputOverlay::ccTouchBegan(CCTouch* touch, CCEvent* event) {
    auto input = typeinfo_cast<CCTextInputNode*>(getParent());
    auto ctx = MultiEditContext::getFromChild(this);

    return input && ctx && ctx->beginMixedPress(input, touch);
}

void MixedInputOverlay::ccTouchMoved(CCTouch* touch, CCEvent* event) {
    if (auto ctx = MultiEditContext::getFromChild(this)) {
        ctx->updateMixedPress(touch);
    }
}

void MixedInputOverlay::ccTouchEnded(CCTouch* touch, CCEvent* event) {
    if (auto ctx = MultiEditContext::getFromChild(this)) {
        ctx->endMixedPress(touch);
    }
}

void MixedInputOverlay::ccTouchCancelled(CCTouch* touch, CCEvent* event) {
    if (auto ctx = MultiEditContext::getFromChild(this)) {
        ctx->cancelMixedPress(touch);
    }
}
