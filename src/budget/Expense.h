#pragma once

#include "../core/Entity.h"
#include <string>

class Expense : public Entity {
    long long amountCents;
    std::string date;
    std::string category;
    std::string description;
public:
    Expense(int id, int ownerId, long long amountCents, const std::string& date,
            const std::string& category, const std::string& description)
        : Entity(id, ownerId), amountCents(amountCents), date(date), category(category),
          description(description) {}

    long long getAmountCents() const { return amountCents; }
    const std::string& getDate() const { return date; }
    const std::string& getCategory() const { return category; }
    const std::string& getDescription() const { return description; }
    void setAmountCents(long long value) { amountCents = value; }
    void setDate(const std::string& value) { date = value; }
    void setCategory(const std::string& value) { category = value; }
    void setDescription(const std::string& value) { description = value; }

    std::string toJson() const override;
};
