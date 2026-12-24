#pragma once

#include "../../ns.hpp"

#include <Geode/ui/BasedButtonSprite.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

#include <Geode/utils/function.hpp>

namespace cw::ui {
    class NumberInputPopup final : public geode::Popup {
        struct Impl;
        std::unique_ptr<Impl> m_impl;

    protected:
        NumberInputPopup();
        ~NumberInputPopup();

        void submit();

        bool init(double defValue, std::string title, geode::ZStringView bg, std::optional<double> min, std::optional<double> max);

    public:
        using SubmitCallback = geode::Function<void(NumberInputPopup*, double)>;

        static NumberInputPopup* create(double defValue, std::string title, std::optional<double> min = std::nullopt, std::optional<double> max = std::nullopt);

        static NumberInputPopup* create(double defValue, std::string title, geode::ZStringView bg, std::optional<double> min = std::nullopt, std::optional<double> max = std::nullopt);

        void setupSubmitBtn(geode::ZStringView text, geode::ZStringView bg = "GJ_button_01.png");

        void setSubmitCallback(SubmitCallback cb);

        void setValue(double value);

        void setMin(double min);
        void setMax(double max);

        void setArrowStep(double step);

        void setPrecision(size_t precision);

        void setInputWidth(float width);

        void setCloseButtonColor(geode::CircleBaseColor color);

        void showResetButton(bool show);

        void enableSlider(bool enable);

        void resetSubmitCallback();

        double getValue() const noexcept;
        double getMin() const noexcept;
        double getMax() const noexcept;

        std::string const& getValueString() const noexcept;

        double getArrowStep() const noexcept;

        size_t getPrecision() const noexcept;

        geode::TextInput* getInputNode() const noexcept;
    };
};