#pragma once
#include "../core/IController.h"
#include "DashboardService.h"
#include "DashboardView.h"

class DashboardController : public IController {
    DashboardService& service;
    DashboardView view;

    void goalSummary(int userId) const;
    void financialSummary(int userId) const;
public:
    explicit DashboardController(DashboardService& service) : service(service) {}
    void showOverview(int userId) const;
    void run() override;
};
