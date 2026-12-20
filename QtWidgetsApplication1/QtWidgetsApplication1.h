#pragma once

#include <QtWidgets/QMainWindow>
#include <string>
#include <ostream>
#include "ui_QtWidgetsApplication1.h"
#include "Queue.h"

using namespace std;

class QLabel;
class QLineEdit;
class QComboBox;
class QCheckBox;
class QPlainTextEdit;
class QTimer;

// Services
const char* getServiceName(int i);
int getServiceMinutes(int i);
const char* getSegmentName(int k);

// Customer information
struct Customer
{
    int ticket = 0;
    string name;
    int service = 0;
    int segment = 4; // standard 
    int arrival = 0;
    bool vip = false;
};

// Display customer information
inline ostream& operator<<(ostream& out, const Customer& c)
{
    out << "Ticket " << c.ticket << " | "
        << c.name << " | "
        << getServiceName(c.service) << " | "
        << getSegmentName(c.segment);

    if (c.vip)
    {
        out << " | VIP";
    }

    return out;
}

// Teller information
struct Teller
{
    bool busy = false;
    Customer current; // copy of customer served
    int remaining = 0;
};

// Main application
class QtWidgetsApplication1 : public QMainWindow
{
    Q_OBJECT

public:
    QtWidgetsApplication1(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onTakeTicket();
    void onNextMinute();
    void onStartStop();
    void onReset();

private:
    void buildGui();
    void refresh();

    void addCustomer(
        const string& name,
        int service,
        int segment,
        bool vip
    );

    void enqueueCustomer(const Customer& c);

    // Files
    bool saveState() const;
    void loadState();
    void logServed(const Customer& c) const;

    Ui::QtWidgetsApplication1Class ui;
    
    // Queue and tellers
    Queue<Customer> line; //template
    Teller tellers[3];

    // Simulation information
    int minute = 0;
    int nextTicket = 1;
    int served = 0;
    int started = 0;
    int totalWait = 0;

    // GUI elements
    QLineEdit* nameEdit = nullptr;
    QComboBox* serviceBox = nullptr;
    QComboBox* segmentBox = nullptr;
    QCheckBox* vipCheck = nullptr;

    QLabel* timeLabel = nullptr;
    QLabel* counterLabel[3] = { nullptr, nullptr, nullptr };
    QLabel* statsLabel = nullptr;

    QPlainTextEdit* queueView = nullptr;
    QTimer* timer = nullptr;
};
