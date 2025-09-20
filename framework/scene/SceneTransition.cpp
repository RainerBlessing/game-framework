#include "SceneTransition.h"
#include <cmath>
#include <algorithm>

namespace framework {

// FadeTransition Implementation
FadeTransition::FadeTransition(bool fadeToBlack, EasingType easing)
    : renderer_(nullptr), duration_(0.0f), elapsed_(0.0f),
      fadeColor_(fadeToBlack ? Color::Black() : Color::White()),
      easing_(easing), complete_(false) {
}

bool FadeTransition::initialize(IRenderer* renderer, float duration) {
    if (!renderer || duration <= 0.0f) {
        return false;
    }

    renderer_ = renderer;
    duration_ = duration;
    elapsed_ = 0.0f;
    complete_ = false;
    return true;
}

void FadeTransition::update(float deltaTime) {
    if (complete_) {
        return;
    }

    elapsed_ += deltaTime;
    if (elapsed_ >= duration_) {
        elapsed_ = duration_;
        complete_ = true;
    }
}

void FadeTransition::render(float progress) {
    if (!renderer_) {
        return;
    }

    float easedProgress = applyEasing(progress);

    // Create fade alpha based on progress
    uint8_t alpha = static_cast<uint8_t>(easedProgress * 255);
    Color fadeWithAlpha = fadeColor_;
    fadeWithAlpha.a = alpha;

    // Render full-screen fade overlay
    Rect screenRect(0, 0, 800, 600); // TODO: Get actual screen dimensions
    renderer_->setBlendMode(BlendMode::Alpha);
    renderer_->drawRect(screenRect, fadeWithAlpha);
    renderer_->setBlendMode(BlendMode::None);
}

bool FadeTransition::isComplete() const {
    return complete_;
}

float FadeTransition::getProgress() const {
    if (duration_ <= 0.0f) {
        return 1.0f;
    }
    return std::min(1.0f, elapsed_ / duration_);
}

void FadeTransition::reset() {
    elapsed_ = 0.0f;
    complete_ = false;
}

void FadeTransition::setFadeColor(const Color& color) {
    fadeColor_ = color;
}

float FadeTransition::applyEasing(float t) const {
    return EasingUtils::apply(easing_, t);
}

// SlideTransition Implementation
SlideTransition::SlideTransition(Direction direction, EasingType easing)
    : renderer_(nullptr), duration_(0.0f), elapsed_(0.0f),
      direction_(direction), easing_(easing), complete_(false) {
}

bool SlideTransition::initialize(IRenderer* renderer, float duration) {
    if (!renderer || duration <= 0.0f) {
        return false;
    }

    renderer_ = renderer;
    duration_ = duration;
    elapsed_ = 0.0f;
    complete_ = false;
    return true;
}

void SlideTransition::update(float deltaTime) {
    if (complete_) {
        return;
    }

    elapsed_ += deltaTime;
    if (elapsed_ >= duration_) {
        elapsed_ = duration_;
        complete_ = true;
    }
}

void SlideTransition::render(float progress) {
    if (!renderer_) {
        return;
    }

    float easedProgress = applyEasing(progress);
    Point offset = getOffset(easedProgress);

    // TODO: Implement slide rendering
    // This would require saving previous frame or implementing viewport offset
    // For now, just render a simple effect
    Rect screenRect(0, 0, 800, 600);
    Color slideColor = Color::Black();
    slideColor.a = static_cast<uint8_t>((1.0f - easedProgress) * 128);

    renderer_->setBlendMode(BlendMode::Alpha);
    renderer_->drawRect(screenRect, slideColor);
    renderer_->setBlendMode(BlendMode::None);
}

bool SlideTransition::isComplete() const {
    return complete_;
}

float SlideTransition::getProgress() const {
    if (duration_ <= 0.0f) {
        return 1.0f;
    }
    return std::min(1.0f, elapsed_ / duration_);
}

void SlideTransition::reset() {
    elapsed_ = 0.0f;
    complete_ = false;
}

float SlideTransition::applyEasing(float t) const {
    return EasingUtils::apply(easing_, t);
}

Point SlideTransition::getOffset(float progress) const {
    int screenWidth = 800;  // TODO: Get actual screen dimensions
    int screenHeight = 600;

    switch (direction_) {
        case Direction::Left:
            return Point(static_cast<int>(-screenWidth * progress), 0);
        case Direction::Right:
            return Point(static_cast<int>(screenWidth * progress), 0);
        case Direction::Up:
            return Point(0, static_cast<int>(-screenHeight * progress));
        case Direction::Down:
            return Point(0, static_cast<int>(screenHeight * progress));
        default:
            return Point(0, 0);
    }
}

// WipeTransition Implementation
WipeTransition::WipeTransition(Direction direction, EasingType easing)
    : renderer_(nullptr), duration_(0.0f), elapsed_(0.0f),
      direction_(direction), easing_(easing), complete_(false) {
}

bool WipeTransition::initialize(IRenderer* renderer, float duration) {
    if (!renderer || duration <= 0.0f) {
        return false;
    }

    renderer_ = renderer;
    duration_ = duration;
    elapsed_ = 0.0f;
    complete_ = false;
    return true;
}

void WipeTransition::update(float deltaTime) {
    if (complete_) {
        return;
    }

    elapsed_ += deltaTime;
    if (elapsed_ >= duration_) {
        elapsed_ = duration_;
        complete_ = true;
    }
}

void WipeTransition::render(float progress) {
    if (!renderer_) {
        return;
    }

    float easedProgress = applyEasing(progress);
    renderWipe(easedProgress);
}

bool WipeTransition::isComplete() const {
    return complete_;
}

float WipeTransition::getProgress() const {
    if (duration_ <= 0.0f) {
        return 1.0f;
    }
    return std::min(1.0f, elapsed_ / duration_);
}

void WipeTransition::reset() {
    elapsed_ = 0.0f;
    complete_ = false;
}

float WipeTransition::applyEasing(float t) const {
    return EasingUtils::apply(easing_, t);
}

void WipeTransition::renderWipe(float progress) {
    if (!renderer_) {
        return;
    }

    int screenWidth = 800;  // TODO: Get actual screen dimensions
    int screenHeight = 600;
    Color wipeColor = Color::Black();

    renderer_->setBlendMode(BlendMode::None);

    switch (direction_) {
        case Direction::LeftToRight: {
            int wipeWidth = static_cast<int>(screenWidth * progress);
            Rect wipeRect(0, 0, wipeWidth, screenHeight);
            renderer_->drawRect(wipeRect, wipeColor);
            break;
        }
        case Direction::RightToLeft: {
            int wipeWidth = static_cast<int>(screenWidth * progress);
            Rect wipeRect(screenWidth - wipeWidth, 0, wipeWidth, screenHeight);
            renderer_->drawRect(wipeRect, wipeColor);
            break;
        }
        case Direction::TopToBottom: {
            int wipeHeight = static_cast<int>(screenHeight * progress);
            Rect wipeRect(0, 0, screenWidth, wipeHeight);
            renderer_->drawRect(wipeRect, wipeColor);
            break;
        }
        case Direction::BottomToTop: {
            int wipeHeight = static_cast<int>(screenHeight * progress);
            Rect wipeRect(0, screenHeight - wipeHeight, screenWidth, wipeHeight);
            renderer_->drawRect(wipeRect, wipeColor);
            break;
        }
        case Direction::Circular: {
            // Simple circular wipe - could be enhanced
            int radius = static_cast<int>(sqrt(screenWidth * screenWidth + screenHeight * screenHeight) * progress * 0.5f);
            Point center(screenWidth / 2, screenHeight / 2);
            // TODO: Implement circular rendering when circle drawing is available
            Rect circleRect(center.x - radius, center.y - radius, radius * 2, radius * 2);
            renderer_->drawRect(circleRect, wipeColor);
            break;
        }
    }
}

// CustomTransition Implementation
CustomTransition::CustomTransition(RenderFunction renderFunc, EasingType easing)
    : renderer_(nullptr), duration_(0.0f), elapsed_(0.0f),
      renderFunction_(renderFunc), easing_(easing), complete_(false) {
}

bool CustomTransition::initialize(IRenderer* renderer, float duration) {
    if (!renderer || duration <= 0.0f || !renderFunction_) {
        return false;
    }

    renderer_ = renderer;
    duration_ = duration;
    elapsed_ = 0.0f;
    complete_ = false;
    return true;
}

void CustomTransition::update(float deltaTime) {
    if (complete_) {
        return;
    }

    elapsed_ += deltaTime;
    if (elapsed_ >= duration_) {
        elapsed_ = duration_;
        complete_ = true;
    }
}

void CustomTransition::render(float progress) {
    if (!renderer_ || !renderFunction_) {
        return;
    }

    float easedProgress = applyEasing(progress);
    renderFunction_(renderer_, easedProgress);
}

bool CustomTransition::isComplete() const {
    return complete_;
}

float CustomTransition::getProgress() const {
    if (duration_ <= 0.0f) {
        return 1.0f;
    }
    return std::min(1.0f, elapsed_ / duration_);
}

void CustomTransition::reset() {
    elapsed_ = 0.0f;
    complete_ = false;
}

float CustomTransition::applyEasing(float t) const {
    return EasingUtils::apply(easing_, t);
}

// TransitionFactory Implementation
std::unique_ptr<ISceneTransition> TransitionFactory::createFade(bool fadeToBlack, EasingType easing) {
    return std::unique_ptr<ISceneTransition>(new FadeTransition(fadeToBlack, easing));
}

std::unique_ptr<ISceneTransition> TransitionFactory::createSlide(SlideTransition::Direction direction, EasingType easing) {
    return std::unique_ptr<ISceneTransition>(new SlideTransition(direction, easing));
}

std::unique_ptr<ISceneTransition> TransitionFactory::createWipe(WipeTransition::Direction direction, EasingType easing) {
    return std::unique_ptr<ISceneTransition>(new WipeTransition(direction, easing));
}

std::unique_ptr<ISceneTransition> TransitionFactory::createCustom(CustomTransition::RenderFunction renderFunc, EasingType easing) {
    return std::unique_ptr<ISceneTransition>(new CustomTransition(renderFunc, easing));
}

// EasingUtils Implementation
float EasingUtils::apply(EasingType type, float t) {
    t = std::max(0.0f, std::min(1.0f, t)); // Clamp to [0,1]

    switch (type) {
        case EasingType::Linear:    return linear(t);
        case EasingType::EaseIn:    return easeIn(t);
        case EasingType::EaseOut:   return easeOut(t);
        case EasingType::EaseInOut: return easeInOut(t);
        case EasingType::Bounce:    return bounce(t);
        case EasingType::Elastic:   return elastic(t);
        case EasingType::Back:      return back(t);
        default:                    return linear(t);
    }
}

float EasingUtils::linear(float t) {
    return t;
}

float EasingUtils::easeIn(float t) {
    return t * t;
}

float EasingUtils::easeOut(float t) {
    return 1.0f - (1.0f - t) * (1.0f - t);
}

float EasingUtils::easeInOut(float t) {
    if (t < 0.5f) {
        return 2.0f * t * t;
    } else {
        return 1.0f - 2.0f * (1.0f - t) * (1.0f - t);
    }
}

float EasingUtils::bounce(float t) {
    if (t < 1.0f / 2.75f) {
        return 7.5625f * t * t;
    } else if (t < 2.0f / 2.75f) {
        t -= 1.5f / 2.75f;
        return 7.5625f * t * t + 0.75f;
    } else if (t < 2.5f / 2.75f) {
        t -= 2.25f / 2.75f;
        return 7.5625f * t * t + 0.9375f;
    } else {
        t -= 2.625f / 2.75f;
        return 7.5625f * t * t + 0.984375f;
    }
}

float EasingUtils::elastic(float t) {
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;

    float p = 0.3f;
    float s = p / 4.0f;
    return -(pow(2.0f, 10.0f * (t - 1.0f)) * sin((t - 1.0f - s) * (2.0f * M_PI) / p));
}

float EasingUtils::back(float t) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;

    return c3 * t * t * t - c1 * t * t;
}

} // namespace framework