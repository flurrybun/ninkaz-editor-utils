#include <Geode/modify/SetGroupIDLayer.hpp>
#include "MultiEditContext.hpp"

#include <Geode/Geode.hpp>
using namespace geode::prelude;

namespace Property {
    constexpr int GroupID = 0;
    constexpr int EditorLayer = 1;
    constexpr int EditorLayer2 = 2;
    constexpr int ZOrder = 3;
    constexpr int Channel = 4;
    constexpr int Order = 5;
};

class $modify(SetGroupIDLayer) {
    struct Fields : MultiEditContext {
        SetGroupIDLayer* popup = nullptr;
        std::unordered_map<GameObject*, int> groupIDs;

        void init(SetGroupIDLayer* popup) {
            this->popup = popup;
            registerSelf(popup);
        }

        float getProperty(GameObject* object, int property) override {
            switch (property) {
                case Property::GroupID:
                    return 0;
                case Property::EditorLayer:
                    return object->m_editorLayer;
                case Property::EditorLayer2:
                    return object->m_editorLayer2;
                case Property::ZOrder:
                    return object->m_zOrder != 0 ? object->m_zOrder : object->m_defaultZOrder;
                default:
                    break;
            }

            if (object->m_classType == GameObjectClassType::Effect) {
                auto ego = static_cast<EffectGameObject*>(object);

                switch (property) {
                    case Property::Channel:
                        return ego->m_channelValue;
                    case Property::Order:
                        return ego->m_ordValue;
                    default:
                        break;
                }
            }

            return 0;
        }

        void setProperty(GameObject* object, int property, float newValue) override {
            switch (property) {
                case Property::GroupID:
                    this->groupIDs[object] = newValue;
                    break;
                case Property::EditorLayer:
                    object->m_editorLayer = newValue;
                    break;
                case Property::EditorLayer2:
                    object->m_editorLayer2 = newValue;
                    break;
                case Property::ZOrder:
                    object->m_zOrder = newValue;
                    break;
                default:
                    break;
            }

            if (object->m_classType == GameObjectClassType::Effect) {
                auto ego = static_cast<EffectGameObject*>(object);

                switch (property) {
                    case Property::Channel:
                        ego->m_channelValue = newValue;
                        break;
                    case Property::Order:
                        ego->m_ordValue = newValue;
                        break;
                    default:
                        break;
                }
            }
        }

        bool hasProperty(GameObject* object, int property) override {
            switch (property) {
                case Property::GroupID:
                case Property::EditorLayer:
                case Property::EditorLayer2:
                case Property::ZOrder:
                    return true;
                case Property::Channel:
                case Property::Order:
                    return object->m_classType == GameObjectClassType::Effect;
                default:
                    return false;
            }
        }

        int getPropertyDecimalPlaces(int intProperty) override {
            return 0;
        }

        PropertyBounds getPropertyBounds(int property) override {
            switch (property) {
                case Property::GroupID:
                    return PropertyBounds(1, 9999);
                case Property::EditorLayer:
                case Property::EditorLayer2:
                case Property::Channel:
                case Property::Order:
                    return PropertyBounds::toInf(0);
                case Property::ZOrder:
                default:
                    return PropertyBounds::negInfToInf();
            }
        }

        void onMixedInputApplied(int property, std::optional<float> value) override {
            updateMixedUI(property, value);

            // switch (property) {
            //     case Property::GroupID:
            //         popup->updateGroupIDButtons();
            //     case Property::EditorLayer:
            //     case Property::EditorLayer2:
            //     case Property::Channel:
            //     case Property::Order:
            //     case Property::ZOrder:
            //         break;
            // }
        }

        CCArray* getObjectArray() override {
            if (popup->m_targetObject) {
                return CCArray::createWithObject(popup->m_targetObject);
            } else {
                return popup->m_targetObjects;
            }
        }
    };

    static void onModify(auto& self) {
#if defined(GEODE_IS_ANDROID)
        (void)self.setHookPriority("SetGroupIDLayer::addGroupID", Priority::VeryLatePre);
#else
        (void)self.setHookPriority("SetGroupIDLayer::onAddGroup", Priority::VeryLatePre);
#endif
    }

    $override
    bool init(GameObject* obj, CCArray* objs) {
        if (!SetGroupIDLayer::init(obj, objs)) return false;

        m_fields->init(this);

        auto addContainer = [&](ZStringView id, int property) {
            CCNode* container = m_mainLayer->getChildByID(id);
            if (container) {
                auto children = container->getChildrenExt();
                m_fields->addNodes(children, property);
            }
        };

        addContainer("editor-layer-container", Property::EditorLayer);
        addContainer("editor-layer-2-container", Property::EditorLayer2);
        addContainer("z-order-container", Property::ZOrder);
        addContainer("add-group-id-container", Property::GroupID);
        addContainer("channel-order-container", Property::Order);
        addContainer("channel-container", Property::Channel);

        m_fields->setupMixed();

        return true;
    }

    // onAddGroup is inlined on windows, but its caller addGroupID is too small to hook on android

#if defined(GEODE_IS_ANDROID)
    $override
    void addGroupID(int id) {
        if (m_fields->groupIDs.empty()) {
            SetGroupIDLayer::addGroupID(id);
        } else {
            addGroupCommon();
        }
    }
#else
    $override
    void onAddGroup(CCObject* sender) {
        if (m_fields->groupIDs.empty()) {
            SetGroupIDLayer::onAddGroup(sender);
        } else {
            addGroupCommon();
        }
    }
#endif

    void addGroupCommon() {
        m_addedGroup = true;

        // https://github.com/geode-sdk/bindings/blob/f857ef354b517ff50795ebf02bfe562903bacc0a/bindings/2.2091/inline/SetGroupIDLayer.cpp#L64

        for (auto object : m_fields->getGameObjects()) {
            auto it = m_fields->groupIDs.find(object);
            int id = (it != m_fields->groupIDs.end()) ? it->second : 0;
            if (id <= 0) continue;

            if (object->addToGroup(id) == 1) {
                LevelEditorLayer::get()->addToGroup(object, id, false);
            }
        }

        this->updateGroupIDButtons();
    }

    $override
    void textChanged(CCTextInputNode* node) {
        int prevGroupID = m_groupIDValue;
        SetGroupIDLayer::textChanged(node);

        if (prevGroupID != m_groupIDValue) {
            m_fields->groupIDs.clear();
        }
    }
};
