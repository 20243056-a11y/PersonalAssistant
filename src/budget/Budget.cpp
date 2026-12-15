#include "Budget.h"

std::string Budget::toJson() const {
    return "{\"id\":" + std::to_string(id) + ",\"ownerId\":" + std::to_string(ownerId) +
           ",\"amountCents\":" + std::to_string(amountCents) + ",\"period\":\"" + period +
           "\",\"category\":\"" + category + "\",\"alertThreshold\":" +
           std::to_string(alertThreshold) + "}";
}
