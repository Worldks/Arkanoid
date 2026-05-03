#ifndef ENTITYMANAGER_H_SENTRTY
#define ENTITYMANAGER_H_SENTRTY


#include "gameObject.h"


#include <vector>


class EntityManager
{
public:
    EntityManager() = default;
    ~EntityManager() {};
    EntityManager(const EntityManager& other) = delete;
    EntityManager& operator=(const EntityManager& other) = delete;
    EntityManager(EntityManager&& other)  = delete;
    EntityManager& operator=(EntityManager&& other) = delete;

    void add(gameObject* obj);
    void markForRemoval(gameObject* obj);
    void sync();
    void clear();

    Carriage* findCarriage();
    Ball* findBall();

    const std::vector<gameObject*>& getAll() const { return m_entities; } 

private:
    std::vector<gameObject*> m_entities;        // очередь содержащая обьекты текущего кадра игры
    std::vector<gameObject*> m_toAdd;           // очередь на добавление (для следующего кадра)
    std::vector<gameObject*> m_toRemove;        // очередь на удаление (для следующего кадра)             
};


#endif