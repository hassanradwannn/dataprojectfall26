#include "StoreGUI.h"
#include "DateValidator.h"
#include "TextIO.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

// Minimal RAII helper that captures std::cout from StoreSystem calls
// so every exact business message is displayed in the GUI status banner.
class CoutCapture {
    std::ostringstream buffer;
    std::streambuf* previous = nullptr;

public:
    CoutCapture() : previous(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(previous); }

    std::string str() const {
        std::string text = buffer.str();
        while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) {
            text.pop_back();
        }
        return text;
    }
};

std::string formatMoney(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount << " EGP";
    return out.str();
}

const char* kAppCss = R"CSS(
window {
    background-color: #FAF7F5;
    color: #2B2329;
    font-family: "Segoe UI", sans-serif;
    font-size: 13px;
}

.header-bar {
    background-color: #FFFFFF;
    border-bottom: 1px solid #EAE0DC;
    padding: 14px 24px;
}

.brand-title {
    font-size: 20px;
    font-weight: 700;
    color: #2B2329;
}

.brand-sub {
    font-size: 12px;
    color: #8A7680;
}

.card {
    background-color: #FFFFFF;
    border: 1px solid #EAE0DC;
    border-radius: 12px;
    padding: 24px;
}

.metric-card {
    background-color: #FFFFFF;
    border: 1px solid #EAE0DC;
    border-radius: 10px;
    padding: 14px 18px;
}

.metric-label {
    font-size: 11px;
    font-weight: 600;
    color: #8A7680;
}

.metric-value {
    font-size: 18px;
    font-weight: 700;
    color: #2B2329;
}

.section-title {
    font-size: 16px;
    font-weight: 700;
    color: #2B2329;
}

.field-label {
    font-size: 12px;
    font-weight: 600;
    color: #5C4B54;
}

entry, spinbutton {
    background-color: #FFFFFF;
    border: 1px solid #DCCFD4;
    border-radius: 8px;
    padding: 6px 10px;
    color: #2B2329;
    min-height: 30px;
}

entry:focus, spinbutton:focus {
    border-color: #B84A6A;
}

button {
    border-radius: 8px;
    padding: 7px 16px;
    font-weight: 600;
    border: 1px solid #E2D4D9;
    background-image: none;
    background-color: #F6EEF1;
    color: #4A2533;
}

button:hover {
    background-color: #EDDDE3;
}

button.primary-btn {
    background-color: #B84A6A;
    border-color: #B84A6A;
    color: #FFFFFF;
}

button.primary-btn:hover {
    background-color: #9E3B58;
    border-color: #9E3B58;
}

button.danger-btn {
    background-color: #FDF0F0;
    border-color: #E8B8B8;
    color: #B83232;
}

button.danger-btn:hover {
    background-color: #F9DADA;
}

stackswitcher button {
    border-radius: 8px;
    padding: 7px 16px;
    background-color: transparent;
    border-color: transparent;
    color: #6B5862;
}

stackswitcher button:checked {
    background-color: #B84A6A;
    color: #FFFFFF;
}

treeview {
    background-color: #FFFFFF;
    color: #2B2329;
    font-size: 13px;
}

treeview:selected {
    background-color: #F3DCE4;
    color: #2B2329;
}

treeview header button {
    background-color: #F7F1F3;
    color: #5C4B54;
    font-weight: 700;
    font-size: 12px;
    border-radius: 0px;
    border: none;
    border-bottom: 1px solid #EAE0DC;
    padding: 8px 10px;
}

.status-bar {
    background-color: #F5ECEF;
    border: 1px solid #E6D5DB;
    border-radius: 8px;
    padding: 8px 14px;
    color: #4A2533;
    font-weight: 500;
}

.status-ok {
    background-color: #EAF7EE;
    border: 1px solid #BEE3C8;
    color: #1F6338;
}

.status-err {
    background-color: #FDEEEE;
    border: 1px solid #F0C2C2;
    color: #9E2A2A;
}

textview, textview text {
    background-color: #FFFFFF;
    color: #2B2329;
    font-family: "Consolas", "Courier New", monospace;
    font-size: 12px;
}
)CSS";

enum ProductCol {
    PCOL_ID = 0,
    PCOL_NAME,
    PCOL_BRAND,
    PCOL_PRICE,
    PCOL_STOCK,
    PCOL_EXPIRY,
    PCOL_STATUS,
    PCOL_STATUS_COLOR,
    PCOL_COUNT
};

enum OrderCol {
    OCOL_ID = 0,
    OCOL_DATE,
    OCOL_PROD_ID,
    OCOL_NAME,
    OCOL_BRAND,
    OCOL_QTY,
    OCOL_RET,
    OCOL_REM,
    OCOL_NET,
    OCOL_STATUS,
    OCOL_COUNT
};

void setStatusBanner(GtkWidget* label, const std::string& message, int kind) {
    gtk_label_set_text(GTK_LABEL(label), message.c_str());
    GtkStyleContext* ctx = gtk_widget_get_style_context(label);
    gtk_style_context_remove_class(ctx, "status-ok");
    gtk_style_context_remove_class(ctx, "status-err");
    if (kind > 0) {
        gtk_style_context_add_class(ctx, "status-ok");
    } else if (kind < 0) {
        gtk_style_context_add_class(ctx, "status-err");
    }
}

GtkListStore* createProductListStore() {
    return gtk_list_store_new(PCOL_COUNT,
                              G_TYPE_STRING,
                              G_TYPE_STRING,
                              G_TYPE_STRING,
                              G_TYPE_STRING,
                              G_TYPE_INT,
                              G_TYPE_STRING,
                              G_TYPE_STRING,
                              G_TYPE_STRING);
}

GtkWidget* createProductTreeView(GtkListStore* model) {
    GtkWidget* tree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(model));
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(tree), TRUE);

    const char* titles[] = {"ID", "Product Name", "Brand", "Price", "Stock", "Expiry Date"};
    for (int col = 0; col < 6; ++col) {
        GtkCellRenderer* renderer = gtk_cell_renderer_text_new();
        if (col == PCOL_PRICE || col == PCOL_STOCK) {
            g_object_set(renderer, "xalign", 1.0f, nullptr);
        }
        GtkTreeViewColumn* column =
            gtk_tree_view_column_new_with_attributes(titles[col], renderer, "text", col, nullptr);
        gtk_tree_view_column_set_resizable(column, TRUE);
        if (col == PCOL_NAME) {
            gtk_tree_view_column_set_expand(column, TRUE);
        }
        gtk_tree_view_append_column(GTK_TREE_VIEW(tree), column);
    }

    GtkCellRenderer* statusRenderer = gtk_cell_renderer_text_new();
    g_object_set(statusRenderer, "weight", PANGO_WEIGHT_BOLD, nullptr);
    GtkTreeViewColumn* statusCol = gtk_tree_view_column_new_with_attributes(
        "Status", statusRenderer, "text", PCOL_STATUS, "foreground", PCOL_STATUS_COLOR, nullptr);
    gtk_tree_view_append_column(GTK_TREE_VIEW(tree), statusCol);

    return tree;
}

void populateProductStore(GtkListStore* store,
                          const ProductList& products,
                          bool onlyInStock,
                          int lowStockThreshold) {
    gtk_list_store_clear(store);

    for (const ProductNode* cur = products.getHead(); cur != nullptr; cur = cur->next) {
        const Product& p = cur->data;
        if (onlyInStock && p.getStockQuantity() <= 0) {
            continue;
        }
        if (lowStockThreshold >= 0 && p.getStockQuantity() >= lowStockThreshold) {
            continue;
        }

        const bool expired = DateValidator::isExpired(p.getExpiryDate());
        const char* statusText = expired ? "EXPIRED" : "Valid";
        const char* statusColor = expired ? "#C0392B" : "#247A4B";

        GtkTreeIter iter;
        gtk_list_store_append(store, &iter);
        gtk_list_store_set(store, &iter,
                           PCOL_ID, p.getProductID().c_str(),
                           PCOL_NAME, p.getName().c_str(),
                           PCOL_BRAND, p.getBrand().c_str(),
                           PCOL_PRICE, formatMoney(p.getPrice()).c_str(),
                           PCOL_STOCK, p.getStockQuantity(),
                           PCOL_EXPIRY, p.getExpiryDate().c_str(),
                           PCOL_STATUS, statusText,
                           PCOL_STATUS_COLOR, statusColor,
                           -1);
    }
}

std::string getSelectedStringCol(GtkWidget* tree, int colIndex) {
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree));
    GtkTreeModel* model = nullptr;
    GtkTreeIter iter;
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        return std::string();
    }
    gchar* raw = nullptr;
    gtk_tree_model_get(model, &iter, colIndex, &raw, -1);
    std::string result = raw ? std::string(raw) : std::string();
    g_free(raw);
    return result;
}

GtkWidget* makeLabeledField(const char* labelText, GtkWidget*& entryOut, bool isPassword = false) {
    GtkWidget* box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget* lbl = gtk_label_new(labelText);
    gtk_widget_set_halign(lbl, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "field-label");

    entryOut = gtk_entry_new();
    if (isPassword) {
        gtk_entry_set_visibility(GTK_ENTRY(entryOut), FALSE);
    }

    gtk_box_pack_start(GTK_BOX(box), lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(box), entryOut, FALSE, FALSE, 0);
    return box;
}

GtkWidget* makeMetricCard(const char* title, GtkWidget*& valueOut) {
    GtkWidget* card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_style_context_add_class(gtk_widget_get_style_context(card), "metric-card");

    GtkWidget* lbl = gtk_label_new(title);
    gtk_widget_set_halign(lbl, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "metric-label");

    valueOut = gtk_label_new("0");
    gtk_widget_set_halign(valueOut, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(valueOut), "metric-value");

    gtk_box_pack_start(GTK_BOX(card), lbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), valueOut, FALSE, FALSE, 0);
    return card;
}

} // namespace

// ---------- Lifecycle ----------

void StoreGUI::applyTheme() const {
    GtkCssProvider* css = gtk_css_provider_new();
    gtk_css_provider_load_from_data(css, kAppCss, -1, nullptr);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(), GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);
}

int StoreGUI::run(int argc, char* argv[]) {
    gtk_init(&argc, &argv);
    applyTheme();

    if (!store.loadData()) {
        GtkWidget* err = gtk_message_dialog_new(
            nullptr, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_CLOSE,
            "Could not load data files from data/*.txt.\nPlease run from the project root directory.");
        gtk_dialog_run(GTK_DIALOG(err));
        gtk_widget_destroy(err);
        return 1;
    }

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "LumiStore — Cosmetics Store Management (Group 07)");
    gtk_window_set_default_size(GTK_WINDOW(window), 1000, 640);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    g_signal_connect(window, "destroy", G_CALLBACK(StoreGUI::onWindowDestroy), this);

    rootStack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(rootStack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    gtk_stack_set_transition_duration(GTK_STACK(rootStack), 180);

    gtk_stack_add_named(GTK_STACK(rootStack), buildAuthScreen(), "auth");
    gtk_stack_add_named(GTK_STACK(rootStack), buildCustomerScreen(), "customer");
    gtk_stack_add_named(GTK_STACK(rootStack), buildAdminScreen(), "admin");

    gtk_container_add(GTK_CONTAINER(window), rootStack);
    gtk_widget_show_all(window);

    gtk_main();
    return 0;
}

// ---------- View Synchronization ----------

void StoreGUI::refreshCustomerViews() {
    const std::string& cid = store.getCurrentCustomerID();
    const Customer* customer = store.getCustomers().searchCustomer(cid);
    if (customer != nullptr) {
        const std::string header = "Signed in as " + customer->getName() + " (" + cid + ")";
        gtk_label_set_text(GTK_LABEL(custHeaderLabel), header.c_str());
    }

    populateProductStore(shopStore, store.getProducts(), true, -1);

    gtk_list_store_clear(historyStore);

    int orderCount = 0;
    double totalOriginal = 0.0;
    double totalRefunded = 0.0;
    std::ostringstream receiptsText;

    for (const OrdersNode* cur = store.getOrders().getHead(); cur != nullptr; cur = cur->next) {
        const Orders& o = cur->data;
        if (o.getCustomerID() != cid) {
            continue;
        }

        const int rem = o.getRemainingReturnable();
        const double orig = o.getTotal();
        const double ref = o.getReturnedQuantity() * o.getUnitPrice();
        const double net = rem * o.getUnitPrice();

        std::string status = "Completed";
        if (o.getReturnedQuantity() >= o.getQuantity()) {
            status = "Fully Returned";
        } else if (o.getReturnedQuantity() > 0) {
            status = "Partially Returned";
        }

        GtkTreeIter iter;
        gtk_list_store_append(historyStore, &iter);
        gtk_list_store_set(historyStore, &iter,
                           OCOL_ID, o.getOrderID().c_str(),
                           OCOL_DATE, o.getOrderDate().c_str(),
                           OCOL_PROD_ID, o.getProductID().c_str(),
                           OCOL_NAME, o.getProductName().c_str(),
                           OCOL_BRAND, o.getBrand().c_str(),
                           OCOL_QTY, o.getQuantity(),
                           OCOL_RET, o.getReturnedQuantity(),
                           OCOL_REM, rem,
                           OCOL_NET, formatMoney(net).c_str(),
                           OCOL_STATUS, status.c_str(),
                           -1);

        receiptsText << "------------------------------------------------------------\n"
                     << "  Order ID     : " << o.getOrderID() << "    Date: " << o.getOrderDate() << "\n"
                     << "  Product      : " << o.getProductName() << " (" << o.getBrand()
                     << ") [" << o.getProductID() << "]\n"
                     << "  Unit Price   : " << formatMoney(o.getUnitPrice()) << "\n"
                     << "  Purchased    : " << o.getQuantity()
                     << "   | Total          : " << formatMoney(orig) << "\n"
                     << "  Returned     : " << o.getReturnedQuantity()
                     << "   | Refunded       : " << formatMoney(ref) << "\n"
                     << "  Returnable   : " << rem
                     << "   | Net Payable    : " << formatMoney(net) << "\n";

        ++orderCount;
        totalOriginal += orig;
        totalRefunded += ref;
    }

    if (orderCount == 0) {
        receiptsText << "No receipts yet. Purchase a cosmetic item from the Shop tab to generate your first receipt.";
    } else {
        receiptsText << "------------------------------------------------------------\n";
    }

    gtk_label_set_text(GTK_LABEL(metricOrders), std::to_string(orderCount).c_str());
    gtk_label_set_text(GTK_LABEL(metricOriginal), formatMoney(totalOriginal).c_str());
    gtk_label_set_text(GTK_LABEL(metricRefunded), formatMoney(totalRefunded).c_str());
    gtk_label_set_text(GTK_LABEL(metricNet), formatMoney(totalOriginal - totalRefunded).c_str());

    const std::string receiptStr = receiptsText.str();
    gtk_text_buffer_set_text(receiptsBuffer, receiptStr.c_str(), -1);
}

void StoreGUI::refreshAdminViews() {
    const std::string header = "Admin Session (" + store.getCurrentAdminID() + ")";
    gtk_label_set_text(GTK_LABEL(adminHeaderLabel), header.c_str());

    populateProductStore(invStore, store.getProducts(), false, -1);

    const int threshold = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(lowStockSpin));
    populateProductStore(lowStockStore, store.getProducts(), false, threshold);
}

bool StoreGUI::showProductDialog(const char* title, const Product* existing,
                                 std::string& outName, std::string& outBrand, double& outPrice,
                                 int& outStock, std::string& outExpiry) {
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        title, GTK_WINDOW(window),
        static_cast<GtkDialogFlags>(GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT),
        "Cancel", GTK_RESPONSE_CANCEL,
        "Save", GTK_RESPONSE_OK,
        nullptr);
    gtk_window_set_default_size(GTK_WINDOW(dialog), 380, -1);

    GtkWidget* content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GtkWidget* grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 12);
    gtk_container_set_border_width(GTK_CONTAINER(grid), 18);
    gtk_box_pack_start(GTK_BOX(content), grid, TRUE, TRUE, 0);

    GtkWidget* eName = gtk_entry_new();
    GtkWidget* eBrand = gtk_entry_new();
    GtkWidget* ePrice = gtk_entry_new();
    GtkWidget* eStock = gtk_entry_new();
    GtkWidget* eExpiry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(eExpiry), "YYYY-MM-DD");

    if (existing != nullptr) {
        gtk_entry_set_text(GTK_ENTRY(eName), existing->getName().c_str());
        gtk_entry_set_text(GTK_ENTRY(eBrand), existing->getBrand().c_str());
        std::ostringstream p;
        p << std::fixed << std::setprecision(2) << existing->getPrice();
        gtk_entry_set_text(GTK_ENTRY(ePrice), p.str().c_str());
        gtk_entry_set_text(GTK_ENTRY(eStock), std::to_string(existing->getStockQuantity()).c_str());
        gtk_entry_set_text(GTK_ENTRY(eExpiry), existing->getExpiryDate().c_str());
    }

    const char* labels[] = {"Product Name", "Brand", "Price (EGP)", "Stock Qty", "Expiry Date"};
    GtkWidget* fields[] = {eName, eBrand, ePrice, eStock, eExpiry};
    for (int i = 0; i < 5; ++i) {
        GtkWidget* lbl = gtk_label_new(labels[i]);
        gtk_widget_set_halign(lbl, GTK_ALIGN_START);
        gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "field-label");
        gtk_widget_set_hexpand(fields[i], TRUE);
        gtk_grid_attach(GTK_GRID(grid), lbl, 0, i, 1, 1);
        gtk_grid_attach(GTK_GRID(grid), fields[i], 1, i, 1, 1);
    }

    gtk_widget_show_all(dialog);
    const gint response = gtk_dialog_run(GTK_DIALOG(dialog));

    bool valid = false;
    if (response == GTK_RESPONSE_OK) {
        outName = gtk_entry_get_text(GTK_ENTRY(eName));
        outBrand = gtk_entry_get_text(GTK_ENTRY(eBrand));
        outExpiry = gtk_entry_get_text(GTK_ENTRY(eExpiry));
        const std::string priceStr = gtk_entry_get_text(GTK_ENTRY(ePrice));
        const std::string stockStr = gtk_entry_get_text(GTK_ENTRY(eStock));

        if (!TextIO::parseDouble(priceStr, outPrice)) {
            setStatusBanner(adminStatusLabel, "Invalid price format. Enter a number like 24.50.", -1);
        } else if (!TextIO::parseInt(stockStr, outStock)) {
            setStatusBanner(adminStatusLabel, "Invalid stock format. Enter a whole number.", -1);
        } else {
            valid = true;
        }
    }

    gtk_widget_destroy(dialog);
    return valid;
}

// ---------- Instance Event Handlers ----------

void StoreGUI::handleCustomerLogin() {
    const std::string user = gtk_entry_get_text(GTK_ENTRY(custLoginUser));
    const std::string pass = gtk_entry_get_text(GTK_ENTRY(custLoginPass));

    CoutCapture capture;
    if (store.loginCustomer(user, pass)) {
        gtk_entry_set_text(GTK_ENTRY(custLoginPass), "");
        refreshCustomerViews();
        setStatusBanner(custStatusLabel, capture.str(), 1);
        gtk_stack_set_visible_child_name(GTK_STACK(rootStack), "customer");
    } else {
        setStatusBanner(authStatusLabel, capture.str(), -1);
    }
}

void StoreGUI::handleCustomerRegister() {
    const std::string name = gtk_entry_get_text(GTK_ENTRY(regName));
    const std::string user = gtk_entry_get_text(GTK_ENTRY(regUser));
    const std::string pass = gtk_entry_get_text(GTK_ENTRY(regPass));

    CoutCapture capture;
    if (store.registerCustomer(name, user, pass)) {
        gtk_entry_set_text(GTK_ENTRY(regName), "");
        gtk_entry_set_text(GTK_ENTRY(regUser), "");
        gtk_entry_set_text(GTK_ENTRY(regPass), "");
        setStatusBanner(authStatusLabel, capture.str() + " You can now sign in.", 1);
    } else {
        setStatusBanner(authStatusLabel, capture.str(), -1);
    }
}

void StoreGUI::handleAdminLogin() {
    const std::string user = gtk_entry_get_text(GTK_ENTRY(adminLoginUser));
    const std::string pass = gtk_entry_get_text(GTK_ENTRY(adminLoginPass));

    CoutCapture capture;
    if (store.loginAdmin(user, pass)) {
        gtk_entry_set_text(GTK_ENTRY(adminLoginPass), "");
        refreshAdminViews();
        setStatusBanner(adminStatusLabel, capture.str(), 1);
        gtk_stack_set_visible_child_name(GTK_STACK(rootStack), "admin");
    } else {
        setStatusBanner(authStatusLabel, capture.str(), -1);
    }
}

void StoreGUI::handleLogout() {
    store.logout();
    setStatusBanner(authStatusLabel, "Signed out cleanly.", 0);
    gtk_stack_set_visible_child_name(GTK_STACK(rootStack), "auth");
}

void StoreGUI::handleBuyProduct() {
    const std::string productID = getSelectedStringCol(shopTree, PCOL_ID);
    if (productID.empty()) {
        setStatusBanner(custStatusLabel, "Select a product from the table first.", -1);
        return;
    }

    const int qty = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(buyQtySpin));
    CoutCapture capture;
    const bool ok = store.buyProduct(productID, qty);
    refreshCustomerViews();
    setStatusBanner(custStatusLabel, capture.str(), ok ? 1 : -1);
}

void StoreGUI::handleReturnProduct() {
    const std::string orderID = getSelectedStringCol(historyTree, OCOL_ID);
    if (orderID.empty()) {
        setStatusBanner(custStatusLabel, "Select an order from your history table first.", -1);
        return;
    }

    const int qty = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(returnQtySpin));
    CoutCapture capture;
    const bool ok = store.returnProduct(orderID, qty);
    refreshCustomerViews();
    setStatusBanner(custStatusLabel, capture.str(), ok ? 1 : -1);
}

void StoreGUI::handleAddProduct() {
    std::string name, brand, expiry;
    double price = 0.0;
    int stock = 0;

    if (!showProductDialog("Add New Cosmetic Product", nullptr, name, brand, price, stock, expiry)) {
        return;
    }

    CoutCapture capture;
    const bool ok = store.addProduct(name, brand, price, stock, expiry);
    refreshAdminViews();
    setStatusBanner(adminStatusLabel, capture.str(), ok ? 1 : -1);
}

void StoreGUI::handleAdjustProduct() {
    const std::string productID = getSelectedStringCol(invTree, PCOL_ID);
    if (productID.empty()) {
        setStatusBanner(adminStatusLabel, "Select a product from the inventory table first.", -1);
        return;
    }

    const Product* existing = store.getProducts().searchProduct(productID);
    if (existing == nullptr) {
        return;
    }

    std::string name, brand, expiry;
    double price = 0.0;
    int stock = 0;
    const std::string title = "Edit Product — " + productID;

    if (!showProductDialog(title.c_str(), existing, name, brand, price, stock, expiry)) {
        return;
    }

    Product updated(productID, name, brand, price, stock, expiry);
    CoutCapture capture;
    const bool ok = store.adjustProduct(productID, updated);
    refreshAdminViews();
    setStatusBanner(adminStatusLabel, capture.str(), ok ? 1 : -1);
}

void StoreGUI::handleDeleteProduct() {
    const std::string productID = getSelectedStringCol(invTree, PCOL_ID);
    if (productID.empty()) {
        setStatusBanner(adminStatusLabel, "Select a product from the inventory table first.", -1);
        return;
    }

    CoutCapture capture;
    const bool ok = store.deleteProduct(productID);
    refreshAdminViews();
    setStatusBanner(adminStatusLabel, capture.str(), ok ? 1 : -1);
}

void StoreGUI::handleRunLowStock() {
    const int threshold = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(lowStockSpin));
    populateProductStore(lowStockStore, store.getProducts(), false, threshold);
    setStatusBanner(adminStatusLabel,
                    "Showing products with stock below " + std::to_string(threshold) + ".", 0);
}

void StoreGUI::handleRunCustomerReport() {
    const std::string cid = gtk_entry_get_text(GTK_ENTRY(reportCustEntry));
    const Customer* customer = store.getCustomers().searchCustomer(cid);

    if (customer == nullptr) {
        gtk_label_set_text(GTK_LABEL(reportResultLabel),
                           "No customer found with that ID. Try C0701, C0702, or C0703.");
        setStatusBanner(adminStatusLabel, "Customer ID '" + cid + "' not found.", -1);
        return;
    }

    const int count = store.getOrders().countOrdersForCustomer(cid);
    std::ostringstream summary;
    summary << "Customer ID :  " << customer->getCustomerID() << "\n"
            << "Full Name   :  " << customer->getName() << "\n"
            << "Username    :  " << customer->getUsername() << "\n"
            << "Total Orders:  " << count;

    gtk_label_set_text(GTK_LABEL(reportResultLabel), summary.str().c_str());
    setStatusBanner(adminStatusLabel, "Customer order report updated for " + cid + ".", 1);
}

void StoreGUI::handleWindowDestroy() {
    store.logout();
    store.saveData();
    gtk_main_quit();
}

// ---------- Static GTK Callback Trampolines ----------

void StoreGUI::onCustomerLogin(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleCustomerLogin(); }
void StoreGUI::onCustomerRegister(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleCustomerRegister(); }
void StoreGUI::onAdminLogin(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleAdminLogin(); }
void StoreGUI::onLogout(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleLogout(); }
void StoreGUI::onBuyProduct(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleBuyProduct(); }
void StoreGUI::onReturnProduct(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleReturnProduct(); }
void StoreGUI::onAddProduct(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleAddProduct(); }
void StoreGUI::onAdjustProduct(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleAdjustProduct(); }
void StoreGUI::onDeleteProduct(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleDeleteProduct(); }
void StoreGUI::onRunLowStock(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleRunLowStock(); }
void StoreGUI::onRunCustomerReport(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleRunCustomerReport(); }
void StoreGUI::onWindowDestroy(GtkWidget*, gpointer userData) { static_cast<StoreGUI*>(userData)->handleWindowDestroy(); }

// ---------- Screen Builders ----------

GtkWidget* StoreGUI::buildAuthScreen() {
    GtkWidget* outer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(outer, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(outer, GTK_ALIGN_CENTER);

    GtkWidget* card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    gtk_widget_set_size_request(card, 430, -1);
    gtk_style_context_add_class(gtk_widget_get_style_context(card), "card");
    gtk_box_pack_start(GTK_BOX(outer), card, FALSE, FALSE, 0);

    GtkWidget* title = gtk_label_new("LumiStore Cosmetics");
    gtk_style_context_add_class(gtk_widget_get_style_context(title), "brand-title");
    GtkWidget* sub = gtk_label_new("Cosmetics Store Management System  •  Group 07");
    gtk_style_context_add_class(gtk_widget_get_style_context(sub), "brand-sub");
    gtk_box_pack_start(GTK_BOX(card), title, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(card), sub, FALSE, FALSE, 0);

    GtkWidget* authStack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(authStack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    GtkWidget* switcher = gtk_stack_switcher_new();
    gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher), GTK_STACK(authStack));
    gtk_widget_set_halign(switcher, GTK_ALIGN_CENTER);

    // Customer Sign In
    GtkWidget* custBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_box_pack_start(GTK_BOX(custBox), makeLabeledField("Username", custLoginUser), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(custBox), makeLabeledField("Password", custLoginPass, true), FALSE, FALSE, 0);
    GtkWidget* custBtn = gtk_button_new_with_label("Sign In as Customer");
    gtk_style_context_add_class(gtk_widget_get_style_context(custBtn), "primary-btn");
    g_signal_connect(custBtn, "clicked", G_CALLBACK(StoreGUI::onCustomerLogin), this);
    g_signal_connect(custLoginPass, "activate", G_CALLBACK(StoreGUI::onCustomerLogin), this);
    gtk_box_pack_start(GTK_BOX(custBox), custBtn, FALSE, FALSE, 4);
    gtk_stack_add_titled(GTK_STACK(authStack), custBox, "cust_login", "Customer");

    // Register
    GtkWidget* regBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_box_pack_start(GTK_BOX(regBox), makeLabeledField("Full Name", regName), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(regBox), makeLabeledField("Choose Username", regUser), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(regBox), makeLabeledField("Choose Password", regPass, true), FALSE, FALSE, 0);
    GtkWidget* regBtn = gtk_button_new_with_label("Create Customer Account");
    gtk_style_context_add_class(gtk_widget_get_style_context(regBtn), "primary-btn");
    g_signal_connect(regBtn, "clicked", G_CALLBACK(StoreGUI::onCustomerRegister), this);
    gtk_box_pack_start(GTK_BOX(regBox), regBtn, FALSE, FALSE, 4);
    gtk_stack_add_titled(GTK_STACK(authStack), regBox, "register", "Register");

    // Admin Sign In
    GtkWidget* adminBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_box_pack_start(GTK_BOX(adminBox), makeLabeledField("Admin Username", adminLoginUser), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(adminBox), makeLabeledField("Admin Password", adminLoginPass, true), FALSE, FALSE, 0);
    GtkWidget* adminBtn = gtk_button_new_with_label("Sign In as Admin");
    gtk_style_context_add_class(gtk_widget_get_style_context(adminBtn), "primary-btn");
    g_signal_connect(adminBtn, "clicked", G_CALLBACK(StoreGUI::onAdminLogin), this);
    g_signal_connect(adminLoginPass, "activate", G_CALLBACK(StoreGUI::onAdminLogin), this);
    gtk_box_pack_start(GTK_BOX(adminBox), adminBtn, FALSE, FALSE, 4);
    gtk_stack_add_titled(GTK_STACK(authStack), adminBox, "admin_login", "Admin");

    gtk_box_pack_start(GTK_BOX(card), switcher, FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(card), authStack, FALSE, FALSE, 0);

    authStatusLabel = gtk_label_new("Welcome! Sign in or create an account to begin.");
    gtk_label_set_line_wrap(GTK_LABEL(authStatusLabel), TRUE);
    gtk_style_context_add_class(gtk_widget_get_style_context(authStatusLabel), "status-bar");
    gtk_box_pack_start(GTK_BOX(card), authStatusLabel, FALSE, FALSE, 4);

    GtkWidget* hint = gtk_label_new("Demo Accounts  •  Customer: layla / pass123   |   Admin: admin / admin123");
    gtk_style_context_add_class(gtk_widget_get_style_context(hint), "brand-sub");
    gtk_box_pack_start(GTK_BOX(card), hint, FALSE, FALSE, 0);

    return outer;
}

GtkWidget* StoreGUI::buildCustomerScreen() {
    GtkWidget* root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    GtkWidget* header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_style_context_add_class(gtk_widget_get_style_context(header), "header-bar");

    GtkWidget* titleBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    GtkWidget* brand = gtk_label_new("LumiStore Cosmetics");
    gtk_widget_set_halign(brand, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(brand), "brand-title");
    custHeaderLabel = gtk_label_new("Customer Portal");
    gtk_widget_set_halign(custHeaderLabel, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(custHeaderLabel), "brand-sub");
    gtk_box_pack_start(GTK_BOX(titleBox), brand, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(titleBox), custHeaderLabel, FALSE, FALSE, 0);

    GtkWidget* tabStack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(tabStack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    GtkWidget* switcher = gtk_stack_switcher_new();
    gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher), GTK_STACK(tabStack));

    GtkWidget* logoutBtn = gtk_button_new_with_label("Log Out");
    g_signal_connect(logoutBtn, "clicked", G_CALLBACK(StoreGUI::onLogout), this);

    gtk_box_pack_start(GTK_BOX(header), titleBox, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(header), switcher, TRUE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(header), logoutBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), header, FALSE, FALSE, 0);

    GtkWidget* body = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_container_set_border_width(GTK_CONTAINER(body), 20);
    gtk_box_pack_start(GTK_BOX(root), body, TRUE, TRUE, 0);

    custStatusLabel = gtk_label_new("Browse available products or manage your orders.");
    gtk_widget_set_halign(custStatusLabel, GTK_ALIGN_FILL);
    gtk_label_set_xalign(GTK_LABEL(custStatusLabel), 0.0f);
    gtk_style_context_add_class(gtk_widget_get_style_context(custStatusLabel), "status-bar");
    gtk_box_pack_start(GTK_BOX(body), custStatusLabel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(body), tabStack, TRUE, TRUE, 0);

    // Tab 1: Shop
    GtkWidget* shopTab = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    shopStore = createProductListStore();
    shopTree = createProductTreeView(shopStore);
    GtkWidget* shopScroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(shopScroll), GTK_SHADOW_IN);
    gtk_container_add(GTK_CONTAINER(shopScroll), shopTree);
    gtk_box_pack_start(GTK_BOX(shopTab), shopScroll, TRUE, TRUE, 0);

    GtkWidget* buyBar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget* qtyLbl = gtk_label_new("Quantity:");
    gtk_style_context_add_class(gtk_widget_get_style_context(qtyLbl), "field-label");
    buyQtySpin = gtk_spin_button_new_with_range(1, 500, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(buyQtySpin), 1);
    GtkWidget* buyBtn = gtk_button_new_with_label("Buy Selected Product");
    gtk_style_context_add_class(gtk_widget_get_style_context(buyBtn), "primary-btn");
    g_signal_connect(buyBtn, "clicked", G_CALLBACK(StoreGUI::onBuyProduct), this);

    gtk_box_pack_end(GTK_BOX(buyBar), buyBtn, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(buyBar), buyQtySpin, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(buyBar), qtyLbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(shopTab), buyBar, FALSE, FALSE, 0);
    gtk_stack_add_titled(GTK_STACK(tabStack), shopTab, "shop", "Shop Products");

    // Tab 2: Order History & Returns
    GtkWidget* histTab = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    historyStore = gtk_list_store_new(OCOL_COUNT,
                                      G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
                                      G_TYPE_STRING, G_TYPE_STRING, G_TYPE_INT,
                                      G_TYPE_INT, G_TYPE_INT, G_TYPE_STRING, G_TYPE_STRING);
    historyTree = gtk_tree_view_new_with_model(GTK_TREE_MODEL(historyStore));
    const char* oTitles[] = {"Order ID", "Date", "Prod ID", "Product Name", "Brand",
                             "Qty", "Returned", "Returnable", "Net Total", "Status"};
    for (int col = 0; col < OCOL_COUNT; ++col) {
        GtkCellRenderer* r = gtk_cell_renderer_text_new();
        GtkTreeViewColumn* c = gtk_tree_view_column_new_with_attributes(oTitles[col], r, "text", col, nullptr);
        gtk_tree_view_column_set_resizable(c, TRUE);
        if (col == OCOL_NAME) gtk_tree_view_column_set_expand(c, TRUE);
        gtk_tree_view_append_column(GTK_TREE_VIEW(historyTree), c);
    }

    GtkWidget* histScroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(histScroll), GTK_SHADOW_IN);
    gtk_container_add(GTK_CONTAINER(histScroll), historyTree);
    gtk_box_pack_start(GTK_BOX(histTab), histScroll, TRUE, TRUE, 0);

    GtkWidget* retBar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget* retLbl = gtk_label_new("Return Quantity:");
    gtk_style_context_add_class(gtk_widget_get_style_context(retLbl), "field-label");
    returnQtySpin = gtk_spin_button_new_with_range(1, 500, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(returnQtySpin), 1);
    GtkWidget* retBtn = gtk_button_new_with_label("Return Selected Order");
    gtk_style_context_add_class(gtk_widget_get_style_context(retBtn), "primary-btn");
    g_signal_connect(retBtn, "clicked", G_CALLBACK(StoreGUI::onReturnProduct), this);

    gtk_box_pack_end(GTK_BOX(retBar), retBtn, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(retBar), returnQtySpin, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(retBar), retLbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(histTab), retBar, FALSE, FALSE, 0);
    gtk_stack_add_titled(GTK_STACK(tabStack), histTab, "history", "Order History & Returns");

    // Tab 3: Receipts
    GtkWidget* recTab = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget* metricsRow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_box_set_homogeneous(GTK_BOX(metricsRow), TRUE);
    gtk_box_pack_start(GTK_BOX(metricsRow), makeMetricCard("TOTAL ORDERS", metricOrders), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(metricsRow), makeMetricCard("ORIGINAL TOTAL", metricOriginal), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(metricsRow), makeMetricCard("TOTAL REFUNDED", metricRefunded), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(metricsRow), makeMetricCard("NET PAYABLE", metricNet), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(recTab), metricsRow, FALSE, FALSE, 0);

    GtkWidget* textView = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(textView), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(textView), FALSE);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(textView), 16);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(textView), 14);
    receiptsBuffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(textView));

    GtkWidget* recScroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(recScroll), GTK_SHADOW_IN);
    gtk_container_add(GTK_CONTAINER(recScroll), textView);
    gtk_box_pack_start(GTK_BOX(recTab), recScroll, TRUE, TRUE, 0);
    gtk_stack_add_titled(GTK_STACK(tabStack), recTab, "receipts", "My Receipts");

    return root;
}

GtkWidget* StoreGUI::buildAdminScreen() {
    GtkWidget* root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    GtkWidget* header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_style_context_add_class(gtk_widget_get_style_context(header), "header-bar");

    GtkWidget* titleBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    GtkWidget* brand = gtk_label_new("LumiStore Admin");
    gtk_widget_set_halign(brand, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(brand), "brand-title");
    adminHeaderLabel = gtk_label_new("Admin Console");
    gtk_widget_set_halign(adminHeaderLabel, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(adminHeaderLabel), "brand-sub");
    gtk_box_pack_start(GTK_BOX(titleBox), brand, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(titleBox), adminHeaderLabel, FALSE, FALSE, 0);

    GtkWidget* tabStack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(tabStack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    GtkWidget* switcher = gtk_stack_switcher_new();
    gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(switcher), GTK_STACK(tabStack));

    GtkWidget* logoutBtn = gtk_button_new_with_label("Log Out");
    g_signal_connect(logoutBtn, "clicked", G_CALLBACK(StoreGUI::onLogout), this);

    gtk_box_pack_start(GTK_BOX(header), titleBox, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(header), switcher, TRUE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(header), logoutBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), header, FALSE, FALSE, 0);

    GtkWidget* body = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_container_set_border_width(GTK_CONTAINER(body), 20);
    gtk_box_pack_start(GTK_BOX(root), body, TRUE, TRUE, 0);

    adminStatusLabel = gtk_label_new("Manage products, check low stock, or view customer order counts.");
    gtk_label_set_xalign(GTK_LABEL(adminStatusLabel), 0.0f);
    gtk_style_context_add_class(gtk_widget_get_style_context(adminStatusLabel), "status-bar");
    gtk_box_pack_start(GTK_BOX(body), adminStatusLabel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(body), tabStack, TRUE, TRUE, 0);

    // Tab 1: All Inventory
    GtkWidget* invTab = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    invStore = createProductListStore();
    invTree = createProductTreeView(invStore);
    GtkWidget* invScroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(invScroll), GTK_SHADOW_IN);
    gtk_container_add(GTK_CONTAINER(invScroll), invTree);
    gtk_box_pack_start(GTK_BOX(invTab), invScroll, TRUE, TRUE, 0);

    GtkWidget* invBar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget* addBtn = gtk_button_new_with_label("+ Add Product");
    gtk_style_context_add_class(gtk_widget_get_style_context(addBtn), "primary-btn");
    GtkWidget* editBtn = gtk_button_new_with_label("Adjust Selected");
    GtkWidget* delBtn = gtk_button_new_with_label("Delete Selected");
    gtk_style_context_add_class(gtk_widget_get_style_context(delBtn), "danger-btn");

    g_signal_connect(addBtn, "clicked", G_CALLBACK(StoreGUI::onAddProduct), this);
    g_signal_connect(editBtn, "clicked", G_CALLBACK(StoreGUI::onAdjustProduct), this);
    g_signal_connect(delBtn, "clicked", G_CALLBACK(StoreGUI::onDeleteProduct), this);

    gtk_box_pack_start(GTK_BOX(invBar), addBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(invBar), editBtn, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(invBar), delBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(invTab), invBar, FALSE, FALSE, 0);
    gtk_stack_add_titled(GTK_STACK(tabStack), invTab, "inventory", "All Inventory");

    // Tab 2: Low-Stock Report
    GtkWidget* lowTab = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    GtkWidget* lowBar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    GtkWidget* threshLbl = gtk_label_new("Show products with stock strictly below:");
    gtk_style_context_add_class(gtk_widget_get_style_context(threshLbl), "field-label");
    lowStockSpin = gtk_spin_button_new_with_range(0, 1000, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(lowStockSpin), 5);
    GtkWidget* runLowBtn = gtk_button_new_with_label("Run Report");
    gtk_style_context_add_class(gtk_widget_get_style_context(runLowBtn), "primary-btn");
    g_signal_connect(runLowBtn, "clicked", G_CALLBACK(StoreGUI::onRunLowStock), this);

    gtk_box_pack_start(GTK_BOX(lowBar), threshLbl, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(lowBar), lowStockSpin, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(lowBar), runLowBtn, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(lowTab), lowBar, FALSE, FALSE, 0);

    lowStockStore = createProductListStore();
    GtkWidget* lowTree = createProductTreeView(lowStockStore);
    GtkWidget* lowScroll = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(lowScroll), GTK_SHADOW_IN);
    gtk_container_add(GTK_CONTAINER(lowScroll), lowTree);
    gtk_box_pack_start(GTK_BOX(lowTab), lowScroll, TRUE, TRUE, 0);
    gtk_stack_add_titled(GTK_STACK(tabStack), lowTab, "lowstock", "Low-Stock Report");

    // Tab 3: Customer Order Report
    GtkWidget* repTab = gtk_box_new(GTK_ORIENTATION_VERTICAL, 16);
    GtkWidget* repCard = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    gtk_style_context_add_class(gtk_widget_get_style_context(repCard), "card");
    gtk_widget_set_size_request(repCard, 480, -1);
    gtk_widget_set_halign(repCard, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(repCard, GTK_ALIGN_START);

    GtkWidget* repTitle = gtk_label_new("Customer Order Count Report");
    gtk_widget_set_halign(repTitle, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(repTitle), "section-title");

    GtkWidget* queryRow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    reportCustEntry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(reportCustEntry), "Enter Customer ID (e.g., C0701)");
    gtk_widget_set_hexpand(reportCustEntry, TRUE);
    GtkWidget* repBtn = gtk_button_new_with_label("Check Orders");
    gtk_style_context_add_class(gtk_widget_get_style_context(repBtn), "primary-btn");
    g_signal_connect(repBtn, "clicked", G_CALLBACK(StoreGUI::onRunCustomerReport), this);
    g_signal_connect(reportCustEntry, "activate", G_CALLBACK(StoreGUI::onRunCustomerReport), this);

    gtk_box_pack_start(GTK_BOX(queryRow), reportCustEntry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(queryRow), repBtn, FALSE, FALSE, 0);

    reportResultLabel = gtk_label_new("Enter a Customer ID above to view their total order count.");
    gtk_widget_set_halign(reportResultLabel, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(reportResultLabel), 0.0f);
    gtk_label_set_line_wrap(GTK_LABEL(reportResultLabel), TRUE);

    gtk_box_pack_start(GTK_BOX(repCard), repTitle, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(repCard), queryRow, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(repCard), reportResultLabel, FALSE, FALSE, 6);
    gtk_box_pack_start(GTK_BOX(repTab), repCard, TRUE, TRUE, 10);
    gtk_stack_add_titled(GTK_STACK(tabStack), repTab, "custreport", "Customer Report");

    return root;
}
