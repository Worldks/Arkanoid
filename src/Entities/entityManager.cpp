#include "entityManager.h"


#include <vector>
#include <algorithm>


void EntityManager::add(gameObject* obj)
{
    m_toAdd.push_back(obj);
}


void EntityManager::markForRemoval(gameObject* obj)
{
    m_toRemove.push_back(obj);
}


void EntityManager::sync()
{
    // 1. Удаляем помеченные
    for(gameObject* victim : m_toRemove)
    {
        auto it = std::find(m_entities.begin(), m_entities.end(), victim);
        if (it != m_entities.end())
        {
            delete *it;
            m_entities.erase(it);
        }
    }
    m_toRemove.clear();

    // 2. Добавляем новые игровые обекты
    for (gameObject* obj : m_toAdd)
    {
        if (obj)
        {
            m_entities.push_back(obj);
        }
    }
    m_toAdd.clear();
}


void EntityManager::clear()
{
    m_toRemove.clear();

    for (auto* obj : m_entities)
    {
        delete obj;
    }
    m_entities.clear();

    for (auto* obj : m_toAdd)
    {
        delete obj;
    }
    m_toAdd.clear();
}


Ball* EntityManager::findBall()
{
    for (auto* obj : m_entities)
    {
        if (obj->getObjectType() == gameObjectType::ball)
        {
            return static_cast<Ball*>(obj);
        }
    }
    return nullptr;
}


Carriage* EntityManager::findCarriage()
{
    for (auto* obj : m_entities)
    {
        if (obj->getObjectType() == gameObjectType::carriage)
        {
            return static_cast<Carriage*>(obj);
        }
    }
    return nullptr;
}