#pragma once

#include "order.h"

#include <iostream>

class HashTable
{
    enum class CellStatus
    {
        Empty = 0,
        Occupied = 1,
        Deleted = 2
    };

    struct Cell
    {
        Order order;
        CellStatus status = CellStatus::Empty;
    };

    static constexpr std::size_t minimumCapacity = 5;
    static constexpr double decreaseCapacityFactor = 0.2;
    static constexpr double increaseCapacityFactor = 0.8;

    std::size_t arrayCapacity;
    Cell *cells;
    std::size_t count = 0;

    static std::size_t reduceNumber(int number);

    static std::size_t reduceString(const std::string &str);

    std::size_t probe(std::size_t key, std::size_t step) const;

    std::size_t findEmpty(std::size_t key) const;

    void resize(std::size_t newCapacity);

  public:
    HashTable();

    explicit HashTable(std::size_t initialCapacity);

    ~HashTable();

    std::size_t size() const;
    std::size_t capacity() const;

    std::size_t hash(const Order &order) const;

    std::size_t find(std::size_t key, const Order &order, std::size_t &steps) const;

    bool contains(std::size_t key, const Order &order) const;

    bool insert(const Order &order);

    bool remove(const Order &order);

    const Order *getOrder(std::size_t index) const;

    void print() const;
};
