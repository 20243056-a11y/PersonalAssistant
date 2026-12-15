#include "Expense.h"

std::string Expense::toJson() const {
    return "{\"id\":" + std::to_string(id) + ",\"ownerId\":" + std::to_string(ownerId) +
           ",\"amountCents\":" + std::to_string(amountCents) + ",\"date\":\"" + date +
           "\",\"category\":\"" + category + "\",\"description\":\"" + description + "\"}";
}
