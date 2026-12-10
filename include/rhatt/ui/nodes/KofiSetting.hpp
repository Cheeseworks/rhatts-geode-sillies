#pragma once

#include <Geode/loader/Setting.hpp>

namespace cw {
    class KofiSettingV3 final : public geode::SettingV3 {
    public:
        static geode::Result<std::shared_ptr<SettingV3>> parse(
            std::string key,
            std::string modID,
            matjson::Value const& json
        );

        bool load(matjson::Value const& json) override;
        bool save(matjson::Value& json) const override;

        bool isDefaultValue() const noexcept override;

        void reset() override;

        geode::SettingNodeV3* createNode(float width) override;
    };

    namespace ui {
        class KofiSettingNodeV3 final : public geode::SettingNodeV3 {
        private:
            geode::Button* m_button = nullptr;

        protected:
            void updateState(cocos2d::CCNode* invoker) override;
            void onCommit() override;
            void onResetToDefault() override;

            bool init(std::shared_ptr<KofiSettingV3> setting, float width);

        public:
            static KofiSettingNodeV3* create(std::shared_ptr<KofiSettingV3> setting, float width);

            bool hasUncommittedChanges() const noexcept override;
            bool hasNonDefaultValue() const noexcept override;

            std::shared_ptr<KofiSettingV3> getSetting() const noexcept;
        };
    };
};