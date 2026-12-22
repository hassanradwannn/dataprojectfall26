#ifndef STORE_GUI_H
#define STORE_GUI_H

#include "StoreSystem.h"

#include <gtk/gtk.h>
#include <string>

class StoreGUI {
private:
    StoreSystem store;

    GtkWidget* window = nullptr;
    GtkWidget* rootStack = nullptr;

    GtkWidget* authStatusLabel = nullptr;
    GtkWidget* custLoginUser = nullptr;
    GtkWidget* custLoginPass = nullptr;
    GtkWidget* regName = nullptr;
    GtkWidget* regUser = nullptr;
    GtkWidget* regPass = nullptr;
    GtkWidget* adminLoginUser = nullptr;
    GtkWidget* adminLoginPass = nullptr;

    GtkWidget* custHeaderLabel = nullptr;
    GtkWidget* custStatusLabel = nullptr;
    GtkListStore* shopStore = nullptr;
    GtkWidget* shopTree = nullptr;
    GtkWidget* buyQtySpin = nullptr;

    GtkListStore* historyStore = nullptr;
    GtkWidget* historyTree = nullptr;
    GtkWidget* returnQtySpin = nullptr;

    GtkWidget* metricOrders = nullptr;
    GtkWidget* metricOriginal = nullptr;
    GtkWidget* metricRefunded = nullptr;
    GtkWidget* metricNet = nullptr;
    GtkTextBuffer* receiptsBuffer = nullptr;

    GtkWidget* adminHeaderLabel = nullptr;
    GtkWidget* adminStatusLabel = nullptr;
    GtkListStore* invStore = nullptr;
    GtkWidget* invTree = nullptr;

    GtkWidget* lowStockSpin = nullptr;
    GtkListStore* lowStockStore = nullptr;

    GtkWidget* reportCustEntry = nullptr;
    GtkWidget* reportResultLabel = nullptr;

    void applyTheme() const;
    GtkWidget* buildAuthScreen();
    GtkWidget* buildCustomerScreen();
    GtkWidget* buildAdminScreen();

    void refreshCustomerViews();
    void refreshAdminViews();
    bool showProductDialog(const char* title, const Product* existing,
                           std::string& outName, std::string& outBrand, double& outPrice,
                           int& outStock, std::string& outExpiry);

    void handleCustomerLogin();
    void handleCustomerRegister();
    void handleAdminLogin();
    void handleLogout();
    void handleBuyProduct();
    void handleReturnProduct();
    void handleAddProduct();
    void handleAdjustProduct();
    void handleDeleteProduct();
    void handleRunLowStock();
    void handleRunCustomerReport();
    void handleWindowDestroy();

    static void onCustomerLogin(GtkWidget* widget, gpointer userData);
    static void onCustomerRegister(GtkWidget* widget, gpointer userData);
    static void onAdminLogin(GtkWidget* widget, gpointer userData);
    static void onLogout(GtkWidget* widget, gpointer userData);
    static void onBuyProduct(GtkWidget* widget, gpointer userData);
    static void onReturnProduct(GtkWidget* widget, gpointer userData);
    static void onAddProduct(GtkWidget* widget, gpointer userData);
    static void onAdjustProduct(GtkWidget* widget, gpointer userData);
    static void onDeleteProduct(GtkWidget* widget, gpointer userData);
    static void onRunLowStock(GtkWidget* widget, gpointer userData);
    static void onRunCustomerReport(GtkWidget* widget, gpointer userData);
    static void onWindowDestroy(GtkWidget* widget, gpointer userData);

public:
    StoreGUI() = default;
    ~StoreGUI() = default;
    StoreGUI(const StoreGUI&) = delete;
    StoreGUI& operator=(const StoreGUI&) = delete;

    int run(int argc, char* argv[]);
};

#endif
