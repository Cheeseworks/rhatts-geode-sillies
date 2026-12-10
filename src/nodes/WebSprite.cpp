#include <rhatt/ui/nodes/WebSprite.hpp>

#include <rhatt/prelude.h>

#include <Geode/Geode.hpp>

#include <asp/sync/Mutex.hpp>

#include <unordered_map>

using namespace geode::prelude;
using namespace cw;

namespace cw::impl {
    static asp::Mutex<std::unordered_map<uint64_t, ByteVector>> WEB_IMG_CACHE;
};

struct WebSprite::Impl final {
    LazySprite* spr = nullptr;

    CCSize size;
    bool loadingCircle = true;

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

    m_impl->task.spawn(
        loadData(std::move(url), cache),
        [this](LoadResult res) {
            if (res.isErr() && m_impl->callback) return m_impl->callback(std::move(res).asErr());

            m_impl->imgData = std::move(res).unwrap();

            m_impl->spr->loadFromData(m_impl->imgData);
        }
    );
}

WebSprite::LoadFuture WebSprite::loadData(std::string url, bool cache) {
    std::optional<uint64_t> urlHash = std::nullopt;

    if (cache) {
        urlHash = fnv1aHash(url);

        auto cacheGuard = impl::WEB_IMG_CACHE.lock();
        if (auto it = cacheGuard->find(*urlHash); it != cacheGuard->end()) co_return Ok(it->second);
    }

    auto req = co_await m_impl->request.get(std::move(url));
    if (req.error()) co_return Err(req.errorMessage());

    auto data = std::move(req).data();

    if (cache) {
        auto cacheGuard = impl::WEB_IMG_CACHE.lock();
        (*cacheGuard)[*urlHash] = data;
    };

    co_return Ok(std::move(data));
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