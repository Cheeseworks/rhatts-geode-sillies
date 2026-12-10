#include <rhatt/ui/nodes/WebSprite.hpp>

#include <rhatt/prelude.h>

#include <Geode/Geode.hpp>
#include <Geode/cocos/textures/CCTextureCache.h>
#include <Geode/utils/async.hpp>

using namespace geode::prelude;
using namespace cw;

struct WebSprite::Impl final {
    LazySprite* spr = nullptr;

    CCSize size;
    bool loadingCircle = true;
    std::string cacheKey;

    LoadCallback callback = nullptr;
    TaskHolder<LoadResult> task;

    ByteVector imgData;

    web::WebRequest request = request::base();
};

WebSprite::WebSprite() : m_impl(std::make_unique<Impl>()) {}
WebSprite::~WebSprite() = default;

bool WebSprite::init(CCSize size, bool loadingCircle) {
    m_impl->size = size;
    m_impl->loadingCircle = loadingCircle;

    if (!CCNodeRGBA::init()) return false;

    setAnchorPoint(anchor::center);
    setContentSize(size);
    ignoreAnchorPointForPosition(false);
    setCascadeColorEnabled(true);
    setCascadeOpacityEnabled(true);

    resetImage();

    return true;
}

void WebSprite::onExit() {
    cancelLoad();
    CCNodeRGBA::onExit();
}

void WebSprite::setRequestInfo(web::WebRequest request) {
    m_impl->request = request;
}

void WebSprite::load(std::string url, LoadCallback callback, bool cache) {
    m_impl->callback = std::move(callback);

    auto const formatUrl = [this](std::string base) {
        StringBuffer url;
        url.append(std::move(base));

        auto q = true;

        for (auto const& [key, value] : m_impl->request.getUrlParams()) {
            url.append("{}{}={}", q ? "?" : "&", key, value);
            q = false;
        };

        return url.str();
    };

    m_impl->cacheKey = cache ? formatUrl(url) : "";

    m_impl->task.spawn(
        loadData(std::move(url), cache),
        [this](LoadResult res) {
            if (res.isErr() && m_impl->callback) return m_impl->callback(std::move(res).asErr());

            m_impl->imgData = std::move(res).unwrap();

            if (m_impl->imgData.empty() && !m_impl->cacheKey.empty()) {
                auto texture = static_cast<CCTexture2D*>(
                    CCTextureCache::get()->m_pTextures->objectForKey(m_impl->cacheKey)
                );

                if (!texture) {
                    if (m_impl->callback) m_impl->callback(Err("cached texture is no longer available"));
                    return;
                };

                if (!m_impl->spr->initWithTexture(texture) && m_impl->callback) m_impl->callback(Err("failed to initialize sprite from cached texture"));

                return;
            };

            m_impl->spr->loadFromData(m_impl->imgData);
        }
    );
}

WebSprite::LoadFuture WebSprite::loadData(std::string url, bool cache) {
    if (cache) {
        auto textureCached = *co_await async::waitForMainThread([key = url] {
            return CCTextureCache::get()->m_pTextures->objectForKey(key);
        });

        if (textureCached) co_return Ok(ByteVector{});
    }

    auto req = co_await m_impl->request.get(std::move(url));
    if (req.error()) co_return Err(req.errorMessage());

    co_return Ok(std::move(req).data());
}

void WebSprite::cancelLoad() {
    m_impl->spr->cancelLoad();
    m_impl->task.cancel();
}

void WebSprite::rescaleContainer() {
    if (m_impl->spr) setContentSize(m_impl->spr->getScaledContentSize());
    updateLayout();
}

void WebSprite::resetImage() {
    if (m_impl->spr) m_impl->spr->removeFromParent();

    m_impl->spr = LazySprite::create(m_impl->size, m_impl->loadingCircle);
    m_impl->spr->setID("sprite");
    m_impl->spr->setAutoResize(true);

    m_impl->spr->setLoadCallback([this](Result<> res) {
        if (m_impl->callback) {
            if (res.isErr()) return m_impl->callback(std::move(res).asErr());
            if (!m_impl->cacheKey.empty()) {
                CCTextureCache::get()->m_pTextures->setObject(
                    m_impl->spr->getTexture(),
                    m_impl->cacheKey
                );
            }
            m_impl->callback(Ok(m_impl->imgData));
        };
    });

    addChildAtPosition(m_impl->spr, Anchor::Center);
}

web::WebRequest const& WebSprite::getRequestInfo() const noexcept {
    return m_impl->request;
}

geode::ByteVector WebSprite::getImageData() const noexcept {
    return m_impl->imgData;
}

LazySprite* WebSprite::getInner() const noexcept {
    return m_impl->spr;
}

WebSprite* WebSprite::create(CCSize size, bool loadingCircle) {
    auto ret = new WebSprite();
    if (ret->init(size, loadingCircle)) {
        ret->autorelease();
        return ret;
    };

    delete ret;
    return nullptr;
}