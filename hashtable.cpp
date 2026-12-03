#include "hashtable.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <utility>

std::size_t HashTable::reduceNumber(int number)
{
    std::size_t sum = 0;

    while (number != 0)
    {
        sum += std::abs(number % 100);
        number /= 100;
    }

    return sum;
}

std::size_t HashTable::reduceString(const std::string &str)
{
    std::size_t sum = 0;

    for (const unsigned char c : str)
        sum += c;

    return sum;
}

std::size_t HashTable::hash(const Order &order) const
{
    const std::size_t date = reduceNumber(order.date.month) + reduceNumber(order.date.day) + reduceNumber(order.date.year);
    return (date + reduceNumber(order.id) + reduceString(order.fullName)) % arrayCapacity;
}

std::size_t HashTable::probe(const std::size_t key, const std::size_t step) const
{
    return (key + step) % arrayCapacity;
}

std::size_t HashTable::findEmpty(const std::size_t key) const
{
    for (std::size_t step = 0; step < arrayCapacity; ++step)
    {
        if (step == 1)
            continue;

        const std::size_t index = probe(key, step);
        if (cells[index].status != CellStatus::Occupied)
            return index;
    }

    return arrayCapacity;
}

std::size_t HashTable::find(const std::size_t key, const Order &order, std::size_t &steps) const
{
    steps = 0;

    for (std::size_t step = 0; step < arrayCapacity; ++step)
    {
        if (step == 1)
            continue;
        const std::size_t index = probe(key, step);
        const Cell &cell = cells[index];
        ++steps;
        if (cell.status == CellStatus::Empty)
            break;
        if (cell.status == CellStatus::Occupied && cell.order.equals(order) && hash(cell.order) == key)
            return index;
    }
    return arrayCapacity;
}

void HashTable::resize(const std::size_t newCapacity)
{
    HashTable replacement(newCapacity);
    for (std::size_t index = 0; index < arrayCapacity; ++index)
    {
        if (cells[index].status == CellStatus::Occupied)
        {
            const Order &order = cells[index].order;
            replacement.cells[replacement.findEmpty(replacement.hash(order))] = cells[index];
        }
    }
    std::swap(cells, replacement.cells);
    std::swap(arrayCapacity, replacement.arrayCapacity);
}

HashTable::HashTable() : HashTable(minimumCapacity)
{
}

HashTable::HashTable(const std::size_t initialCapacity)
    : arrayCapacity(std::max(initialCapacity, minimumCapacity)), cells(new Cell[arrayCapacity])
{
}

HashTable::~HashTable()
{
    delete[] cells;
}

std::size_t HashTable::size() const
{
    return count;
}

std::size_t HashTable::capacity() const
{
    return arrayCapacity;
}

bool HashTable::contains(const std::size_t key, const Order &order) const
{
    std::size_t steps;
    return find(key, order, steps) != arrayCapacity;
}

const Order *HashTable::getOrder(std::size_t index) const
{
    return index < arrayCapacity && cells[index].status == CellStatus::Occupied ? &cells[index].order : nullptr;
}

bool HashTable::insert(const Order &order)
{
    const std::size_t key = hash(order);
    if (contains(key, order))
        return false;
    
    const std::size_t index = findEmpty(key);
    cells[index].order = order;
    cells[index].status = CellStatus::Occupied;
    ++count;

    if (static_cast<double>(count) / arrayCapacity >= increaseCapacityFactor)
    {
        resize(arrayCapacity * 2 + 1);
    }

    return true;
}

bool HashTable::remove(const Order &order)
{
    std::size_t steps;
    const std::size_t index = find(hash(order), order, steps);
    if (index == arrayCapacity)
        return false;
    cells[index].status = CellStatus::Deleted;
    --count;

    if (arrayCapacity > minimumCapacity && static_cast<double>(count) / arrayCapacity <= decreaseCapacityFactor)
        resize(arrayCapacity / 2);

    return true;
}

void HashTable::print() const
{
    for (std::size_t index = 0; index < arrayCapacity; index++)
    {
        const auto &[order, status] = cells[index];

        std::cout << index << " [" << static_cast<int>(status) << "]";
        if (status == CellStatus::Occupied)
            std::cout << ' ' << order.date.year << '-' << order.date.month << '-' << order.date.day << " | "
                      << order.fullName << " | " << order.id;
        std::cout << '\n';
    }
}
