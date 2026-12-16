#pragma once
#include "IRepository.h"
#include <optional>

// Adds lookup and id generation on top of the basic repository contract.
template <typename T>
class IEntityRepository : public IRepository<T> {
public:
    virtual std::optional<T> findById(int id) const = 0;
    virtual int generateId() = 0;
};
