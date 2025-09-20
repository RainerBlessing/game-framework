#ifndef FRAMEWORK_SCENE_SCENETRANSITION_H
#define FRAMEWORK_SCENE_SCENETRANSITION_H

#include "rendering/IRenderer.h"
#include <functional>
#include <memory>

namespace framework {

/**
 * @brief Transition easing types
 */
enum class EasingType {
    Linear,         // Constant speed
    EaseIn,         // Slow start, fast end
    EaseOut,        // Fast start, slow end
    EaseInOut,      // Slow start and end, fast middle
    Bounce,         // Bouncing effect
    Elastic,        // Elastic effect
    Back            // Overshoot and return
};

/**
 * @brief Abstract base class for scene transitions
 */
class ISceneTransition {
public:
    virtual ~ISceneTransition() = default;

    /**
     * @brief Initialize transition
     * @param renderer Renderer instance
     * @param duration Transition duration in seconds
     * @return true if successful
     */
    virtual bool initialize(IRenderer* renderer, float duration) = 0;

    /**
     * @brief Update transition
     * @param deltaTime Time since last update
     */
    virtual void update(float deltaTime) = 0;

    /**
     * @brief Render transition effect
     * @param progress Transition progress (0.0 - 1.0)
     */
    virtual void render(float progress) = 0;

    /**
     * @brief Check if transition is complete
     * @return true if finished
     */
    virtual bool isComplete() const = 0;

    /**
     * @brief Get current progress
     * @return Progress value (0.0 - 1.0)
     */
    virtual float getProgress() const = 0;

    /**
     * @brief Reset transition to beginning
     */
    virtual void reset() = 0;
};

/**
 * @brief Fade transition effect
 */
class FadeTransition : public ISceneTransition {
public:
    /**
     * @brief Constructor
     * @param fadeToBlack Whether to fade to black or white
     * @param easing Easing function type
     */
    FadeTransition(bool fadeToBlack = true, EasingType easing = EasingType::EaseInOut);

    bool initialize(IRenderer* renderer, float duration) override;
    void update(float deltaTime) override;
    void render(float progress) override;
    bool isComplete() const override;
    float getProgress() const override;
    void reset() override;

    /**
     * @brief Set fade color
     * @param color Color to fade to
     */
    void setFadeColor(const Color& color);

private:
    IRenderer* renderer_;
    float duration_;
    float elapsed_;
    Color fadeColor_;
    EasingType easing_;
    bool complete_;

    float applyEasing(float t) const;
};

/**
 * @brief Slide transition effect
 */
class SlideTransition : public ISceneTransition {
public:
    /**
     * @brief Slide direction
     */
    enum class Direction {
        Left,
        Right,
        Up,
        Down
    };

    /**
     * @brief Constructor
     * @param direction Slide direction
     * @param easing Easing function type
     */
    SlideTransition(Direction direction = Direction::Left, EasingType easing = EasingType::EaseOut);

    bool initialize(IRenderer* renderer, float duration) override;
    void update(float deltaTime) override;
    void render(float progress) override;
    bool isComplete() const override;
    float getProgress() const override;
    void reset() override;

private:
    IRenderer* renderer_;
    float duration_;
    float elapsed_;
    Direction direction_;
    EasingType easing_;
    bool complete_;

    float applyEasing(float t) const;
    Point getOffset(float progress) const;
};

/**
 * @brief Wipe transition effect
 */
class WipeTransition : public ISceneTransition {
public:
    /**
     * @brief Wipe direction
     */
    enum class Direction {
        LeftToRight,
        RightToLeft,
        TopToBottom,
        BottomToTop,
        Circular
    };

    /**
     * @brief Constructor
     * @param direction Wipe direction
     * @param easing Easing function type
     */
    WipeTransition(Direction direction = Direction::LeftToRight, EasingType easing = EasingType::Linear);

    bool initialize(IRenderer* renderer, float duration) override;
    void update(float deltaTime) override;
    void render(float progress) override;
    bool isComplete() const override;
    float getProgress() const override;
    void reset() override;

private:
    IRenderer* renderer_;
    float duration_;
    float elapsed_;
    Direction direction_;
    EasingType easing_;
    bool complete_;

    float applyEasing(float t) const;
    void renderWipe(float progress);
};

/**
 * @brief Custom transition using callback functions
 */
class CustomTransition : public ISceneTransition {
public:
    /**
     * @brief Custom render function type
     */
    using RenderFunction = std::function<void(IRenderer*, float)>;

    /**
     * @brief Constructor
     * @param renderFunc Custom render function
     * @param easing Easing function type
     */
    CustomTransition(RenderFunction renderFunc, EasingType easing = EasingType::Linear);

    bool initialize(IRenderer* renderer, float duration) override;
    void update(float deltaTime) override;
    void render(float progress) override;
    bool isComplete() const override;
    float getProgress() const override;
    void reset() override;

private:
    IRenderer* renderer_;
    float duration_;
    float elapsed_;
    RenderFunction renderFunction_;
    EasingType easing_;
    bool complete_;

    float applyEasing(float t) const;
};

/**
 * @brief Transition factory for creating transition instances
 */
class TransitionFactory {
public:
    /**
     * @brief Create fade transition
     * @param fadeToBlack Whether to fade to black
     * @param easing Easing type
     * @return Transition instance
     */
    static std::unique_ptr<ISceneTransition> createFade(bool fadeToBlack = true,
                                                        EasingType easing = EasingType::EaseInOut);

    /**
     * @brief Create slide transition
     * @param direction Slide direction
     * @param easing Easing type
     * @return Transition instance
     */
    static std::unique_ptr<ISceneTransition> createSlide(SlideTransition::Direction direction = SlideTransition::Direction::Left,
                                                         EasingType easing = EasingType::EaseOut);

    /**
     * @brief Create wipe transition
     * @param direction Wipe direction
     * @param easing Easing type
     * @return Transition instance
     */
    static std::unique_ptr<ISceneTransition> createWipe(WipeTransition::Direction direction = WipeTransition::Direction::LeftToRight,
                                                        EasingType easing = EasingType::Linear);

    /**
     * @brief Create custom transition
     * @param renderFunc Custom render function
     * @param easing Easing type
     * @return Transition instance
     */
    static std::unique_ptr<ISceneTransition> createCustom(CustomTransition::RenderFunction renderFunc,
                                                          EasingType easing = EasingType::Linear);
};

/**
 * @brief Easing function utilities
 */
class EasingUtils {
public:
    /**
     * @brief Apply easing function to progress value
     * @param type Easing type
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float apply(EasingType type, float t);

    /**
     * @brief Linear interpolation
     * @param t Progress value (0.0 - 1.0)
     * @return Linear value
     */
    static float linear(float t);

    /**
     * @brief Ease in function
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float easeIn(float t);

    /**
     * @brief Ease out function
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float easeOut(float t);

    /**
     * @brief Ease in-out function
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float easeInOut(float t);

    /**
     * @brief Bounce function
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float bounce(float t);

    /**
     * @brief Elastic function
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float elastic(float t);

    /**
     * @brief Back function (overshoot)
     * @param t Progress value (0.0 - 1.0)
     * @return Eased value
     */
    static float back(float t);
};

} // namespace framework

#endif // FRAMEWORK_SCENE_SCENETRANSITION_H