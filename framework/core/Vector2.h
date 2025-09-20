#ifndef FRAMEWORK_CORE_VECTOR2_H
#define FRAMEWORK_CORE_VECTOR2_H

namespace framework {

/**
 * @brief 2D Vector class for position, velocity, and direction calculations
 *
 * A simple 2D vector implementation supporting basic mathematical operations
 * commonly needed in game development such as position tracking, velocity
 * calculations, and direction vectors.
 */
class Vector2 {
public:
    float x;  ///< X component
    float y;  ///< Y component

    /**
     * @brief Default constructor - creates zero vector
     */
    Vector2() : x(0.0f), y(0.0f) {}

    /**
     * @brief Constructor with components
     * @param x X component
     * @param y Y component
     */
    Vector2(float x, float y) : x(x), y(y) {}

    /**
     * @brief Copy constructor
     * @param other Vector to copy
     */
    Vector2(const Vector2& other) : x(other.x), y(other.y) {}

    /**
     * @brief Assignment operator
     * @param other Vector to assign
     * @return Reference to this vector
     */
    Vector2& operator=(const Vector2& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
        }
        return *this;
    }

    // Arithmetic operators
    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }

    Vector2 operator*(float scalar) const {
        return Vector2(x * scalar, y * scalar);
    }

    Vector2 operator/(float scalar) const {
        return Vector2(x / scalar, y / scalar);
    }

    // Compound assignment operators
    Vector2& operator+=(const Vector2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vector2& operator-=(const Vector2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vector2& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    Vector2& operator/=(float scalar) {
        x /= scalar;
        y /= scalar;
        return *this;
    }

    // Comparison operators
    bool operator==(const Vector2& other) const {
        return (x == other.x && y == other.y);
    }

    bool operator!=(const Vector2& other) const {
        return !(*this == other);
    }

    /**
     * @brief Calculate the length (magnitude) of the vector
     * @return Length of the vector
     */
    float length() const;

    /**
     * @brief Calculate the squared length of the vector (faster than length())
     * @return Squared length of the vector
     */
    float lengthSquared() const {
        return x * x + y * y;
    }

    /**
     * @brief Normalize the vector to unit length
     * @return Normalized vector
     */
    Vector2 normalized() const;

    /**
     * @brief Normalize this vector in place
     */
    void normalize();

    /**
     * @brief Calculate dot product with another vector
     * @param other Other vector
     * @return Dot product result
     */
    float dot(const Vector2& other) const {
        return x * other.x + y * other.y;
    }

    /**
     * @brief Calculate distance to another vector
     * @param other Other vector
     * @return Distance between vectors
     */
    float distance(const Vector2& other) const;

    /**
     * @brief Calculate squared distance to another vector (faster than distance())
     * @param other Other vector
     * @return Squared distance between vectors
     */
    float distanceSquared(const Vector2& other) const {
        Vector2 diff = *this - other;
        return diff.lengthSquared();
    }

    /**
     * @brief Create a zero vector
     * @return Zero vector (0, 0)
     */
    static Vector2 zero() {
        return Vector2(0.0f, 0.0f);
    }

    /**
     * @brief Create a unit vector pointing right
     * @return Right vector (1, 0)
     */
    static Vector2 right() {
        return Vector2(1.0f, 0.0f);
    }

    /**
     * @brief Create a unit vector pointing up
     * @return Up vector (0, 1)
     */
    static Vector2 up() {
        return Vector2(0.0f, 1.0f);
    }

    /**
     * @brief Create a unit vector pointing left
     * @return Left vector (-1, 0)
     */
    static Vector2 left() {
        return Vector2(-1.0f, 0.0f);
    }

    /**
     * @brief Create a unit vector pointing down
     * @return Down vector (0, -1)
     */
    static Vector2 down() {
        return Vector2(0.0f, -1.0f);
    }
};

// Global operators for scalar multiplication
inline Vector2 operator*(float scalar, const Vector2& vector) {
    return vector * scalar;
}

} // namespace framework

#endif // FRAMEWORK_CORE_VECTOR2_H