#pragma once

#include "../core/Entity.h"
#include <string>

class Budget : public Entity {
    long long amountCents;
    std::string period;
    std::string category;
    int alertThreshold;
public:
    Budget(int id, int ownerId, long long amountCents, const std::string& period,
           const std::string& category, int alertThreshold)
        : Entity(id, ownerId), amountCents(amountCents), period(period),
          category(category), alertThreshold(alertThreshold) {}

    long long getAmountCents() const { return amountCents; }
    const std::string& getPeriod() const { return period; }
    const std::string& getCategory() const { return category; }
    int getAlertThreshold() const { return alertThreshold; }
    void setAmountCents(long long value) { amountCents = value; }
    void setPeriod(const std::string& value) { period = value; }
    void setCategory(const std::string& value) { category = value; }
    void setAlertThreshold(int value) { alertThreshold = value; }

    std::string toJson() const override;
};
