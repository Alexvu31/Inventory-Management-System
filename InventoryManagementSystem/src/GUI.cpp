//Yassines

#include <nana/gui.hpp>
#include <nana/gui/widgets/menubar.hpp>
#include <nana/gui/widgets/menu.hpp>
#include <nana/gui/widgets/listbox.hpp>
#include <nana/gui/widgets/label.hpp>
#include <nana/gui/widgets/textbox.hpp>
#include <nana/gui/widgets/button.hpp>
#include <memory>
#include "InventoryManager.h"
#include "Product.h"
#include "PurchaseTransaction.h"
#include "SalesTransaction.h"
#include "GUI.h"
#include "Transaction.h"
#include "DataManager.h"

using namespace nana;

void showMainWindow(InventoryManager& manager) {
    form fm{ API::make_center(800, 600) };
    fm.caption("Inventory Management System");

    // ---------------- Menubar ----------------
    menubar menubar_{ fm };

    // Products menu
    menubar_.push_back("Products");

    // Transactions menu
    menubar_.push_back("Transactions");

    // Analytics menu
    menubar_.push_back("Analytics");

    // ---------------- Listboxes ----------------
    listbox lbProducts(fm, rectangle{ 10, 30, 380, 500 });
    lbProducts.append_header("ID", 50);
    lbProducts.append_header("Name", 150);
    lbProducts.append_header("Category", 100);
    lbProducts.append_header("Unit Price", 80);
    lbProducts.append_header("Qty", 50);

    listbox lbTransactions(fm, rectangle{ 400, 30, 380, 500 });
    lbTransactions.append_header("TID", 80);
    lbTransactions.append_header("Date", 140);
    lbTransactions.append_header("PID", 50);
    lbTransactions.append_header("Qty", 50);
    lbTransactions.append_header("Total", 80);

    // ---------------- Populate function ----------------
    auto populate = [&]() {
        // Products
        lbProducts.clear();
        auto cat_prod = lbProducts.append("Products");
        for (const auto& p : manager.listProducts()) {
            cat_prod.append({
                std::to_string(p->getId()),
                p->getName(),
                p->getCategory(),
                std::to_string(p->getUnitPrice()),
                std::to_string(p->getQuantity())
                });
        }

        // Transactions
        lbTransactions.clear();
        auto cat_trx = lbTransactions.append("Transactions");
        for (const auto& t : manager.getTransactions()) {
            cat_trx.append({
                t->getTransactionId(),
                t->getDate(),
                std::to_string(t->getProductId()),
                std::to_string(t->getQuantity()),
                std::to_string(t->getTotalAmount())
                });
        }
        };

    populate(); // initial population

    // ---------------- Menubar handlers ----------------
    // "Add Product" menu item with inline handler
    menubar_.at(0).append("Add Product", [&](menu::item_proxy&) {
        form dialog{ fm, API::make_center(350, 250) };
        dialog.caption("Add Product");

        label lId{ dialog, "ID:" };        lId.move({ 10, 10 });
        textbox tbId{ dialog };            tbId.move({ 120, 10 }); tbId.size({ 200, 25 });

        label lName{ dialog, "Name:" };    lName.move({ 10, 45 });
        textbox tbName{ dialog };          tbName.move({ 120, 45 }); tbName.size({ 200, 25 });

        label lCat{ dialog, "Category:" }; lCat.move({ 10, 80 });
        textbox tbCat{ dialog };           tbCat.move({ 120, 80 }); tbCat.size({ 200, 25 });

        label lUnit{ dialog, "Unit Price:" }; lUnit.move({ 10, 115 });
        textbox tbUnit{ dialog };             tbUnit.move({ 120, 115 }); tbUnit.size({ 200, 25 });

        label lQty{ dialog, "Quantity:" }; lQty.move({ 10, 150 });
        textbox tbQty{ dialog };           tbQty.move({ 120, 150 }); tbQty.size({ 200, 25 });

        button ok{ dialog, "OK" }; ok.move({ 120, 190 });
        button cancel{ dialog, "Cancel" }; cancel.move({ 220, 190 });

        ok.events().click([&] {
            try {
                int id = std::stoi(tbId.text());
                std::string name = tbName.text();
                std::string cat = tbCat.text();
                double unit = std::stod(tbUnit.text());
                int qty = std::stoi(tbQty.text());

                manager.addProduct(std::make_shared<Product>(id, name, cat, unit, qty));
            }
            catch (...) {
                msgbox mb(dialog, "Error");
                mb << "Invalid input. Please try again.";
                mb.show();
                return;
            }
            dialog.close();
            populate();
            });

        cancel.events().click([&] {
            dialog.close();
            });

        dialog.show();
        });

    menubar_.at(0).append("Edit Product");

    // "Record Purchase" menu item with inline handler
    menubar_.at(1).append("Record Purchase", [&](menu::item_proxy&) {
        form dialog{ fm, API::make_center(350, 200) };
        dialog.caption("Record Purchase");

        label lTid{ dialog, "TID:" };        lTid.move({ 10, 10 });
        textbox tbTid{ dialog };            tbTid.move({ 120, 10 }); tbTid.size({ 200, 25 });

        label lPid{ dialog, "Product ID:" }; lPid.move({ 10, 45 });
        textbox tbPid{ dialog };            tbPid.move({ 120, 45 }); tbPid.size({ 200, 25 });

        label lQty{ dialog, "Quantity:" };  lQty.move({ 10, 80 });
        textbox tbQty{ dialog };            tbQty.move({ 120, 80 }); tbQty.size({ 200, 25 });

        label lUnit{ dialog, "Unit Cost:" }; lUnit.move({ 10, 115 });
        textbox tbUnit{ dialog };            tbUnit.move({ 120, 115 }); tbUnit.size({ 200, 25 });

        button ok{ dialog, "OK" }; ok.move({ 120, 150 });
        button cancel{ dialog, "Cancel" }; cancel.move({ 220, 150 });

        ok.events().click([&] {
            try {
                std::string tid = tbTid.text();
                int pid = std::stoi(tbPid.text());
                int qty = std::stoi(tbQty.text());
                double unit = std::stod(tbUnit.text());
                std::string date = "Today";

                auto tptr = std::make_shared<PurchaseTransaction>(tid, date, pid, qty, unit);
                manager.recordPurchase(tptr);
            }
            catch (...) {
                msgbox mb(dialog, "Error");
                mb << "Invalid input. Please check your values!";
                mb.show();
                return;
            }
            dialog.close();
            populate();
            });

        cancel.events().click([&] {
            dialog.close();
            });

        dialog.show();
        });

    menubar_.at(1).append("Record Sale");
    menubar_.at(2).append("Show Summary");

    fm.show();
    exec();
}