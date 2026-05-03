#ifndef PHYSICS_H_SENTRY
#define PHYSICS_H_SENTRY


#include <box2d/box2d.h>


extern const void* DEATH_SEGMENT_USERDATA;
extern const void* BORDERS_SEGMENT_USERDATA;


class Physics   /* Singletone? Static class? or MAYERS SINGLETONE*/
{
public:
    Physics();
    ~Physics();
    
    static b2Vec2 glfwToBox2dCoordinates(b2Vec2 glfwCoordinate);    // Should make parametr as reference?
    static b2Vec2 box2dToGlfwCoordinates(b2Vec2 Box2DCoordinate);   // Should make parametr as reference?
    static void stepSimulation();
    static const b2WorldId& getWorld();
    static b2ContactEvents contactEvents();
    static b2Vec2 PixelToMeter(b2Vec2 velocity);
    static float PixelToMeter(float scalar);
    static void increaseVelocity(const b2BodyId& bodyId, float scale);
    static void setVelocity(b2BodyId bodyId, b2Vec2 velocity);
    static void setPosition(b2BodyId bodyId, b2Vec2 position);
    static b2Vec2 getVelocity(b2BodyId bodyId);
    static b2Vec2 getPosition(b2BodyId bodyId);
    static void horizontalReflectVelocity(const b2BodyId& bodyId);
    
private:
    static b2WorldId m_physicsWorldId;
    static float m_timeStep;
    static int m_subStepCount;
};

#endif