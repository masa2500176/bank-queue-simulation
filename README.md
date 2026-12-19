# Bank Customer Service Simulation

A Qt desktop application (C++) that simulates how a bank branch serves its customers. Customers take a ticket and wait in a **priority queue** (a linked list written from scratch). Three tellers serve them, and VIP customers are served first. The simulation is saved to files, so it continues where it stopped.

## Features
- Take a ticket with a name, a service and a customer segment, and mark the customer as VIP if needed
- Priority queue: VIP customers go first, ordered by segment; everyone else keeps their arrival order
- Three tellers, each serving one customer at a time
- Simulated time: move one minute at a time, or let it run automatically (one minute per second)
- Live statistics: waiting customers, served customers and average waiting time
- The simulation is saved when the window closes and restored when it opens again
- A history file records every customer who finished

## Services and segments

| Service | Time |
|---|---|
| Deposit | 5 minutes |
| Withdrawal | 3 minutes |
| Transfer | 7 minutes |
| Account Opening | 10 minutes |

| Segment number | Segment |
|---|---|
| 1 | Private |
| 2 | Prime |
| 3 | Business |
| 4 | Standard |

**Priority rule:** a VIP customer's priority is the segment number (1 is served first). Customers who are not VIP all have priority 5. Customers with the same priority are served in the order they arrived.

## Use case scenario

**Who uses it.** The branch manager and the reception employee of a busy bank branch. The reception employee issues tickets to customers as they walk in. The manager uses the screen to see how long people are waiting and how the tellers are doing.

**Where and when.** A bank branch with three open teller windows, on a busy morning such as the first days of the month, when salaries are paid and many customers come in for deposits, withdrawals and transfers.

**The problem without the system.** Customers stand in one informal line. People do not know how long they will wait, and arguments start about who came first. VIP customers (such as Private banking clients) have to be found and moved to the front by hand, which is slow and unfair to everyone else. Tellers finish a customer and wait for the next one to walk up. The manager has no record of how many customers were served or how long they waited.

**How the project solves it, step by step**
1. The employee opens the application. If the branch was open earlier, the previous state is loaded from `bank_state.txt`, so the queue and the tellers are exactly as they were.
2. A customer, Ahmed, arrives for a Deposit. The employee types his name, chooses **Deposit** and **Standard**, and clicks **Take Ticket**. He gets ticket number 1 and appears in the waiting list.
3. A Private banking client, Mona, arrives for a Transfer. The employee chooses **Transfer** and **Private**, ticks **VIP Customer** and clicks **Take Ticket**. She appears at the **top** of the list, ahead of Ahmed, although she arrived later.
4. Time moves forward, either by clicking **Next Minute** or by pressing **Start / Stop** to let it run automatically. As soon as a teller is free, the customer at the front of the list goes to that teller.
5. Each teller panel shows the ticket number, the customer's name and the minutes remaining. When the time is over, the teller becomes available again and takes the next customer.
6. Every finished customer is added to `served_customers.txt` with the date, ticket, service and finishing minute.
7. The bottom of the screen shows the number of waiting customers, the number served and the average waiting time. The manager uses these numbers to decide whether another teller is needed.
8. At the end of the day the employee closes the window. The simulation is saved. **Reset** clears everything and starts a new day.

**The result.** Customers are served in a fair and predictable order, VIP customers are served first without any manual work, tellers always know who is next, and the manager has a complete record and live statistics.

## How the program works
1. `Queue.h` implements the priority queue as a linked list. Each node stores the customer, its priority and a pointer to the next node.
2. Taking a ticket creates a `Customer` and places it in the queue by priority.
3. Each minute, tellers that have finished become free, and free tellers take the customer at the front of the queue.
4. The screen is refreshed after every change.
5. The state is written to a text file when the window closes and read again when it opens.

## Data structure: priority queue (`Queue.h`)

| Operation | What it does | Cost |
|---|---|---|
| `enqueue(value, priority)` | Inserts the customer in the right place | O(1) at the front or back, O(n) in the middle |
| `dequeue()` | Removes the first customer | O(1) |
| `front()` | Returns the first customer without removing them | O(1) |
| `empty()` / `size()` | Is the queue empty / how many are waiting | O(1) |
| `display(out)` | Prints the queue from front to back | O(n) |
| `forEach(action)` | Visits every customer (used when saving) | O(n) |

The destructor deletes all nodes to prevent memory leaks. Copying the queue is disabled so that two queues never share the same nodes.

## Files

| File | Purpose |
|---|---|
| `bank_state.txt` | The saved simulation: statistics, busy tellers and waiting customers. Created when the window closes. |
| `served_customers.txt` | History of every finished customer. A line is added each time a service ends. |
| `bank_state_damaged.txt` | If the saved state cannot be read, it is renamed to this file and a new simulation starts. |

All files are created next to the `.exe`.

## Project files

| File | Content |
|---|---|
| `main.cpp` | Starts the application and shows the window |
| `QtWidgetsApplication1.h` | The `Customer` and `Teller` structures and the main window class |
| `QtWidgetsApplication1.cpp` | The GUI, the simulation, and saving and loading |
| `Queue.h` | The priority queue |
| `Queue.cpp` | Includes `Queue.h`. The queue is a template, so its code lives in the header. |

## How to build and run
1. Install Visual Studio with the **Qt Visual Studio Tools** extension and Qt **6.12.1** (MSVC 2022, 64-bit).
2. Clone the repository: `git clone https://github.com/masa2500176/bank-queue-simulation.git`
3. Open `QtWidgetsApplication1.slnx` in Visual Studio.
4. If it asks, select your Qt version under **Project → Properties → Qt Project Settings**.
5. Choose **Debug** and **x64**, then press **F5**.

## Team

| Member | Part |
|---|---|
| Member 1 (Rawan) | GUI design |
| Member 2 (Bothayna) | Priority queue data structure |
| Member 3 (Masa) | Customer management and simulation |
| Member 4 (Retaj) | File handling and saving |
| Member 5 (Loai) | Main program, timer, reset and statistics |
