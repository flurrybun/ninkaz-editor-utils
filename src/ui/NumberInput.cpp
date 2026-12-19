#include "NumberInput.hpp"

#include <Geode/Geode.hpp>
using namespace geode::prelude;

static std::string formatValue(double value, int minDecimals) {
    int decimals = std::max(minDecimals, 0);
    int cap = decimals + 12;
    double tolerance = std::fabs(value) * 1e-6 + 1e-9;

    std::string text = numToString(value, decimals);
    while (decimals < cap) {
        auto parsed = numFromString<double>(text);
        if (parsed && std::fabs(parsed.unwrap() - value) <= tolerance) break;

        text = numToString(value, ++decimals);
    }

    return text;
}

bool NumberInput::init(InputCallback callback, Options options) {
    if (!CCNode::init()) return false;

    m_callback = std::move(callback);
    m_options = std::move(options);
    m_value = m_options.initialValue;

    this->setAnchorPoint({ 0.5f, 0.5f });
    this->setLayout(
        SimpleRowLayout::create()
            ->setGap(10.f)
            ->setMainAxisScaling(AxisScaling::Fit)
            ->setCrossAxisScaling(AxisScaling::Fit)
    );

    m_input = TextInput::create(70.f, "Num", "bigFont.fnt");
    m_input->setFilter("0123456789.-");
    // m_input->getInputNode()->m_numberInput = true;
    m_input->setString(formatValue(m_options.initialValue, m_options.decimalPlaces));
    m_input->setCallback([this](const std::string& str) {
        Result<double> value = numFromString<double>(str.empty() ? "0" : str);
        if (!value) return;

        this->m_value = *value;
        m_callback(*value);
    });
    m_input->setFocusCallback([this](TextInput::FocusState focus) {
        if (focus != TextInput::FocusState::Focused) return;

        Result<double> value = numFromString<double>(m_input->getString());
        if (value.unwrapOr(0.0) == 0.0) {
            m_input->setString("");
        }
    });

    if (auto str = m_options.label) {
        m_label = Label::create(*str, "goldFont.fnt");
        m_label->setAnchorPoint({ 1.f, 0.5f });
        m_label->setScale(0.6f);

        this->addChild(m_label);
    }

    m_decrementBtn = Button::createWithSpriteFrameName(
        "edit_leftBtn_001.png",
        [this](CCObject* sender) {
            setValue(m_value - 1);
        }
    );

    m_incrementBtn = Button::createWithSpriteFrameName(
        "edit_rightBtn_001.png",
        [this](CCObject* sender) {
            setValue(m_value + 1);
        }
    );

    this->addChild(m_decrementBtn);
    this->addChild(m_input);
    this->addChild(m_incrementBtn);

    this->updateLayout();

    return true;
}

void NumberInput::setValue(double value) {
    m_value = value;
    m_input->setString(formatValue(value, m_options.decimalPlaces));

    if (m_callback) m_callback(value);
}

void NumberInput::setEnabled(bool enabled) {
    m_input->setEnabled(enabled);
    m_decrementBtn->setEnabled(enabled);
    m_incrementBtn->setEnabled(enabled);

    GLubyte opacity = enabled ? 255 : 100;
    m_label->setOpacity(opacity);
    m_input->getBGSprite()->setOpacity(opacity * (90.f / 255.f));
    m_input->getContentLabel()->setOpacity(opacity);
    m_input->getPlaceholderLabel()->setOpacity(opacity);
    m_decrementBtn->setOpacity(opacity);
    m_incrementBtn->setOpacity(opacity);
}

NumberInput* NumberInput::create(InputCallback callback, Options options) {
    auto node = new NumberInput;

    if (node->init(std::move(callback), std::move(options))) {
        node->autorelease();
        return node;
    }

    delete node;
    return nullptr;
}
