#pragma once

#include "../../ns.hpp"

#include <Geode/ui/LazySprite.hpp>

namespace cw::ui {
    class WebSprite final : public cocos2d::CCNodeRGBA {
        struct Impl;
        std::unique_ptr<Impl> m_impl;

    protected:
        WebSprite();
        ~WebSprite();

        void onExit() override;

        bool init(cocos2d::CCSize size, bool loadingCircle);

    public:
        using LoadResult = geode::Result<geode::ByteVector>;

        using LoadCallback = geode::Function<void(LoadResult)>;
        using LoadFuture = arc::Future<LoadResult>;

        static WebSprite* create(cocos2d::CCSize size, bool loadingCircle = true);

        void setRequestInfo(geode::utils::web::WebRequest request);

        void load(std::string url, LoadCallback callback, bool cache = true);

        // Returns an empty byte vector when the URL is already present in the texture cache.
        LoadFuture loadData(std::string url, bool cache = true);

        void cancelLoad();

        void rescaleContainer();
        void resetImage();

        geode::utils::web::WebRequest const& getRequestInfo() const noexcept;
        geode::ByteVector getImageData() const noexcept;

        geode::LazySprite* getInner() const noexcept;
    };
};