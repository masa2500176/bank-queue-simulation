
#include "QtWidgetsApplication1.h"

#include <QCoreApplication>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QTimer>
#include <QMessageBox>
#include <QFile>
#include <QSaveFile>
#include <QTextStream>
#include <QDateTime>
#include <QCloseEvent>
#include <QStringList>
#include <QList>

#include <cstdlib>
#include <ctime>
#include <sstream>

using namespace std;

// Service names
const char* getServiceName(int i)
{
    const char* services[] = {
        "Deposit",
        "Withdrawal",
        "Transfer",
        "Account Opening"
    };

    if (i < 0 || i >= 4)
        return "Unknown";

    return services[i];
}

// Service durations 
int getServiceMinutes(int i)
{
    int minutes[] = { 5, 3, 7, 10 };

    if (i < 0 || i >= 4)
        return 0;

    return minutes[i];
}

// Customer segment names
const char* getSegmentName(int k)
{
    const char* segments[] = {
        "Private",
        "Prime",
        "Business",
        "Standard"
    };

    if (k < 1 || k > 4)
        return "Unknown";

    return segments[k - 1];
}

// Person 4: File Handling and Data Persistence
static QString dataPath(const QString& fileName)
{
    return QCoreApplication::applicationDirPath()
        + "/" + fileName;
// this function determines the file path used to store the saved simulation data.
}

// Person 4: File Handling and Data Persistence
static QString customerToText(const Customer& c)
{
// This function converts customer information into text format so it can be saved to a file.
    QStringList fields;

    fields << QString::number(c.ticket)
        << QString::number(c.service)
        << QString::number(c.segment)
        << QString::number(c.vip ? 1 : 0)
        << QString::number(c.arrival)
        << QString::fromStdString(c.name);

    return fields.join('\t');
}

// Person 4: File Handling and Data Persistence
static bool customerFromText(
// This function reads customer information from text and converts it back into customer data.
    const QStringList& fields,
    int first,
    Customer& c)
{
    if (fields.size() != first + 6)
        return false;

    int numbers[5];

    for (int i = 0; i < 5; i++)
    {
        bool ok = false;
        numbers[i] = fields[first + i].toInt(&ok);

        if (!ok || numbers[i] < 0)
            return false;
    }

    if (numbers[1] > 3 ||
        numbers[2] < 1 ||
        numbers[2] > 4 ||
        numbers[3] > 1)
    {
        return false;
    }

    c.ticket = numbers[0];
    c.service = numbers[1];
    c.segment = numbers[2];
    c.vip = (numbers[3] == 1);
    c.arrival = numbers[4];
    c.name = fields[first + 5].toStdString();

    return true;
}


// PERSON 5: Constructor and timer initialization
QtWidgetsApplication1::QtWidgetsApplication1(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    srand(static_cast<unsigned int>(time(nullptr)));

    buildGui();

    // Create the simulation timer
    timer = new QTimer(this);

    // Connect timer to simulation function
    connect(timer, &QTimer::timeout,
        this, &QtWidgetsApplication1::onNextMinute);

    // Load previously saved simulation
    loadState();

    // Update the GUI
    refresh();
}


// Person 1: Improve GUI design and layout.
void QtWidgetsApplication1::buildGui()
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    setWindowTitle("Bank Customer Service Simulation");

    resize(1100, 800);
    setMinimumSize(850, 650);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);

    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    // Main theme
    setStyleSheet(R"(
        QMainWindow {
            background-color: #151A30;
        }

        QWidget {
            color: #F1F5F9;
            font-family: "Segoe UI";
            font-size: 13px;
        }

        QGroupBox {
            background-color: #222A45;
            border: 2px solid #7657E8;
            border-radius: 10px;
            margin-top: 12px;
            padding: 12px;
            font-weight: bold;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
            color: #22D3EE;
        }

        QLineEdit, QComboBox {
            background-color: #303B5C;
            color: white;
            border: 1px solid #526080;
            border-radius: 6px;
            padding: 8px;
            min-height: 22px;
        }

        QComboBox QAbstractItemView {
            background-color: #222A45;
            color: white;
            selection-background-color: #7657E8;
        }

        QCheckBox {
            color: #FBBF24;
            spacing: 8px;
            font-weight: bold;
        }

        QPlainTextEdit {
            background-color: #101629;
            color: #22D3EE;
            border: 2px solid #7657E8;
            border-radius: 8px;
            padding: 10px;
            font-family: Consolas;
            font-size: 13px;
        }

        QLabel {
            color: #F1F5F9;
        }

        QPushButton {
            color: white;
            border: none;
            border-radius: 8px;
            padding: 10px;
            font-weight: bold;
            min-height: 25px;
        }

        QPushButton:hover {
            border: 2px solid white;
        }

        QPushButton:pressed {
            padding-top: 12px;
            padding-bottom: 8px;
        }
    )");

    // Title
    QLabel* title =
        new QLabel("Bank Customer Service System");

    title->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        "color: #22D3EE;"
        "padding: 5px;"
    );

    mainLayout->addWidget(title);

    // Time label
    timeLabel = new QLabel("Time: 0 minutes");

    timeLabel->setStyleSheet(
        "font-size: 16px;"
        "font-weight: bold;"
        "color: #FBBF24;"
        "padding: 5px;"
    );

    mainLayout->addWidget(timeLabel);

    // Customer form
    QGroupBox* customerBox =
        new QGroupBox("Take a Ticket");

    QFormLayout* form =
        new QFormLayout(customerBox);

    nameEdit = new QLineEdit();

    serviceBox = new QComboBox();

    for (int i = 0; i < 4; i++)
        serviceBox->addItem(getServiceName(i));

    segmentBox = new QComboBox();

    for (int i = 1; i < 5; i++)
        segmentBox->addItem(getSegmentName(i));

    vipCheck = new QCheckBox("VIP Customer");

    form->addRow("Customer Name:", nameEdit);
    form->addRow("Service:", serviceBox);
    form->addRow("Segment:", segmentBox);
    form->addRow("", vipCheck);

    mainLayout->addWidget(customerBox);

    // Buttons
    QHBoxLayout* buttonLayout =
        new QHBoxLayout();

    QPushButton* takeButton =
        new QPushButton("Take Ticket");

    QPushButton* nextButton =
        new QPushButton("Next Minute");

    QPushButton* startButton =
        new QPushButton("Start / Stop");

    QPushButton* resetButton =
        new QPushButton("Reset");

    takeButton->setStyleSheet(
        "background-color: #00A878;"
    );

    nextButton->setStyleSheet(
        "background-color: #168AAD;"
    );

    startButton->setStyleSheet(
        "background-color: #7657E8;"
    );

    resetButton->setStyleSheet(
        "background-color: #E05263;"
    );

    buttonLayout->addWidget(takeButton);
    buttonLayout->addWidget(nextButton);
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(resetButton);

    mainLayout->addLayout(buttonLayout);

    // Connect buttons
    connect(takeButton, &QPushButton::clicked,
        this, &QtWidgetsApplication1::onTakeTicket);

    connect(nextButton, &QPushButton::clicked,
        this, &QtWidgetsApplication1::onNextMinute);

    connect(startButton, &QPushButton::clicked,
        this, &QtWidgetsApplication1::onStartStop);

    connect(resetButton, &QPushButton::clicked,
        this, &QtWidgetsApplication1::onReset);

    // WAITING CUSTOMERS - ABOVE TELLERS
    QGroupBox* queueBox =
        new QGroupBox("Waiting Customers");

    QVBoxLayout* queueLayout =
        new QVBoxLayout(queueBox);

    queueView = new QPlainTextEdit();
    queueView->setReadOnly(true);
    queueView->setMinimumHeight(220);

    queueLayout->addWidget(queueView);

    // Queue gets more space
    mainLayout->addWidget(queueBox, 3);

    // TELLERS - BELOW WAITING CUSTOMERS
    QGroupBox* tellerBox =
        new QGroupBox("Tellers");

    QHBoxLayout* tellerLayout =
        new QHBoxLayout(tellerBox);

    for (int i = 0; i < 3; i++)
    {
        counterLabel[i] = new QLabel(
            "Teller " + QString::number(i + 1)
            + ": Available"
        );

        counterLabel[i]->setAlignment(Qt::AlignCenter);
        counterLabel[i]->setWordWrap(true);
        counterLabel[i]->setMinimumHeight(65);

        counterLabel[i]->setStyleSheet(
            "background-color: #303B5C;"
            "border-radius: 6px;"
            "padding: 10px;"
            "font-weight: bold;"
        );

        tellerLayout->addWidget(counterLabel[i]);
    }

    mainLayout->addWidget(tellerBox, 1);

    // Statistics
    statsLabel = new QLabel();

    statsLabel->setStyleSheet(
        "background-color: #222A45;"
        "border: 1px solid #7657E8;"
        "border-radius: 8px;"
        "padding: 10px;"
        "font-weight: bold;"
        "color: #22D3EE;"
    );

    mainLayout->addWidget(statsLabel);
}

// Add a customer
void QtWidgetsApplication1::addCustomer(
    const string& name,
    int service,
    int segment,
    bool vip)
{
    Customer c;

    c.ticket = nextTicket++;
    c.name = name;
    c.service = service;
    c.segment = segment;
    c.arrival = minute;
    c.vip = vip;

    enqueueCustomer(c);

    refresh();
}

// Add customer according to priority
void QtWidgetsApplication1::enqueueCustomer(
    const Customer& c)
{
    int priority = 5;

    if (c.vip)
        priority = c.segment;

    line.enqueue(c, priority);
}

// Take Ticket button
void QtWidgetsApplication1::onTakeTicket()
{
    QString name =
        nameEdit->text().simplified();

    if (name.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Please enter the customer name."
        );

        return;
    }

    int service = serviceBox->currentIndex();
    int segment = segmentBox->currentIndex() + 1;
    bool vip = vipCheck->isChecked();

    addCustomer(
        name.toStdString(),
        service,
        segment,
        vip
    );

    // No success pop-up anymore
    nameEdit->clear();
    vipCheck->setChecked(false);
}

// Next Minute button
void QtWidgetsApplication1::onNextMinute()
{
    minute++;

    // Update busy tellers
    for (int i = 0; i < 3; i++)
    {
        if (tellers[i].busy)
        {
            tellers[i].remaining--;

            if (tellers[i].remaining <= 0)
            {
                tellers[i].busy = false;

                served++;

                logServed(tellers[i].current);
            }
        }
    }

    // Give waiting customers to available tellers
    for (int i = 0; i < 3; i++)
    {
        if (!tellers[i].busy && !line.empty())
        {
            Customer c = line.front();

            totalWait += minute - c.arrival;
            started++;

            tellers[i].current = c;
            tellers[i].remaining =
                getServiceMinutes(c.service);

            tellers[i].busy = true;

            line.dequeue();
        }
    }

    refresh();
}


// PERSON 5: Start and stop simulation
void QtWidgetsApplication1::onStartStop()
{
    if (timer->isActive())
    {
        timer->stop();
    }
    else
    {
        // One simulation minute every real second
        timer->start(1000);
    }
}



// PERSON 5: Reset simulation
void QtWidgetsApplication1::onReset()
{
    // Stop timer
    timer->stop();

    // Clear waiting customers
    while (!line.empty())
    {
        line.dequeue();
    }

    // Reset all tellers
    for (int i = 0; i < 3; i++)
    {
        tellers[i] = Teller();
    }

    // Reset simulation information
    minute = 0;
    nextTicket = 1;
    served = 0;
    started = 0;
    totalWait = 0;

    // Update GUI
    refresh();
}


// Refresh GUI
void QtWidgetsApplication1::refresh()
{
    timeLabel->setText(
        "Time: " + QString::number(minute)
        + " minutes"
    );


// PERSON 5: Refresh GUI and statistics
void QtWidgetsApplication1::refresh()
{
    // Update simulation time
    timeLabel->setText(
        "Time: " + QString::number(minute)
        + " minutes"
    );

    // Update teller information
    for (int i = 0; i < 3; i++)
    {
        if (tellers[i].busy)
        {
            QString info =
                "Teller " + QString::number(i + 1)
                + ": Serving Ticket "
                + QString::number(tellers[i].current.ticket)
                + " - "
                + QString::fromStdString(
                    tellers[i].current.name
                )
                + " | Remaining: "
                + QString::number(tellers[i].remaining)
                + " minutes";

            counterLabel[i]->setText(info);
        }
        else
        {
            counterLabel[i]->setText(
                "Teller " + QString::number(i + 1)
                + ": Available"
            );
        }
    }

    // Update waiting queue
    ostringstream output;
    line.display(output);

    queueView->setPlainText(
        QString::fromStdString(output.str())
    );

    // Update statistics
    QString stats =
        "Waiting Customers: "
        + QString::number(line.size())
        + " | Served Customers: "
        + QString::number(served);

    // Calculate average waiting time
    if (started > 0)
    {
        stats += " | Average Waiting Time: "
            + QString::number(
                static_cast<double>(totalWait) / started,
                'f',
                1
            )
            + " minutes";
    }

    statsLabel->setText(stats);
}

    // Update waiting queue
    ostringstream output;

    line.display(output);

    queueView->setPlainText(
        QString::fromStdString(output.str())
    );

    // Update statistics
    QString stats =
        "Waiting Customers: "
        + QString::number(line.size())
        + " | Served Customers: "
        + QString::number(served);

    if (started > 0)
    {
        stats += " | Average Waiting Time: "
            + QString::number(
                static_cast<double>(totalWait) / started,
                'f',
                1
            )
            + " minutes";
    }

    statsLabel->setText(stats);
}
// Person 4: File Handling and Data Persistence
// Save simulation
bool QtWidgetsApplication1::saveState() const
{
// This function saves the current simulation state,including customer queues, tellers, and statistics.
    QSaveFile file(dataPath("bank_state.txt"));

    if (!file.open(
        QIODevice::WriteOnly | QIODevice::Text))
    {
        return false;
    }

    QTextStream out(&file);

    out << "STATS\t"
        << minute << '\t'
        << nextTicket << '\t'
        << served << '\t'
        << started << '\t'
        << totalWait << '\n';

    for (int i = 0; i < 3; i++)
    {
        if (tellers[i].busy)
        {
            out << "TELLER\t"
                << i << '\t'
                << tellers[i].remaining << '\t'
                << customerToText(tellers[i].current)
                << '\n';
        }
    }

    line.forEach([&out](const Customer& c)
        {
            out << "WAITING\t"
                << customerToText(c)
                << '\n';
        });

    out.flush();

    return file.commit();
}

// Load saved simulation
void QtWidgetsApplication1::loadState()
{
// This function loads previously saved simulation data and restores the simulation state.
    QFile file(dataPath("bank_state.txt"));

    if (!file.exists())
        return;

    bool valid = file.open(
        QIODevice::ReadOnly | QIODevice::Text
    );

    int stats[5] = { 0, 1, 0, 0, 0 };
    bool hasStats = false;

    Teller saved[3];

    QList<Customer> waiting;

    QTextStream in(&file);

    while (valid && !in.atEnd())
    {
        QStringList fields =
            in.readLine().split('\t');

        Customer c;

        if (fields[0] == "STATS" &&
            fields.size() == 6)
        {
            for (int i = 0; i < 5; i++)
            {
                bool ok = false;

                stats[i] =
                    fields[i + 1].toInt(&ok);

                valid = valid && ok && stats[i] >= 0;
            }

            hasStats = true;
        }
        else if (fields[0] == "TELLER" &&
            customerFromText(fields, 3, c))
        {
            bool okIndex = false;
            bool okTime = false;

            int i = fields[1].toInt(&okIndex);
            int remaining = fields[2].toInt(&okTime);

            valid = okIndex && okTime &&
                i >= 0 && i < 3 && remaining > 0;

            if (valid)
            {
                saved[i].busy = true;
                saved[i].current = c;
                saved[i].remaining = remaining;
            }
        }
        else if (fields[0] == "WAITING" &&
            customerFromText(fields, 1, c))
        {
            waiting.append(c);
        }
        else
        {
            valid = false;
        }
    }

    file.close();

    if (!valid || !hasStats)
    {
        QFile::remove(
            dataPath("bank_state_damaged.txt")
        );

        QFile::rename(
            dataPath("bank_state.txt"),
            dataPath("bank_state_damaged.txt")
        );

        QMessageBox::warning(
            this,
            "File Error",
            "The saved data could not be read. "
            "Starting a new simulation."
        );

        return;
    }

    minute = stats[0];
    nextTicket = stats[1];
    served = stats[2];
    started = stats[3];
    totalWait = stats[4];

    for (int i = 0; i < 3; i++)
    {
        tellers[i] = saved[i];
    }

    for (const Customer& c : waiting)
    {
        enqueueCustomer(c);
    }
}

void QtWidgetsApplication1::logServed(
    const Customer& c) const
{
// This function records information about served customers in a text file for future reference.
    QFile file(dataPath("served_customers.txt"));

    if (!file.open(
        QIODevice::Append | QIODevice::Text))
    {
        return;
    }

    QTextStream out(&file);

    out << QDateTime::currentDateTime().toString(
        "yyyy-MM-dd hh:mm:ss"
    )
        << " | Ticket " << c.ticket
        << " | " << QString::fromStdString(c.name)
        << " | " << getServiceName(c.service)
        << " | " << getSegmentName(c.segment)
        << (c.vip ? " | VIP" : "")
        << " | finished at minute " << minute
        << '\n';
}


// PERSON 5: Save simulation before closing
void QtWidgetsApplication1::closeEvent(QCloseEvent* event)
{
    // Stop simulation timer
    timer->stop();

    // Save current simulation state
    if (!saveState())
    {
        QMessageBox::warning(
            this,
            "File Error",
            "The simulation could not be saved."
        );
    }

    event->accept();
}

