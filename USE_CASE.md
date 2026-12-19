# Use Case Scenario: Bank Queue Management
## Who uses the system
- **Front-desk employee:** issues tickets to arriving customers.
- **Tellers (3 counters):** the screen shows which customer each teller is serving, and the system assigns the next customer automatically when a teller becomes free.
- **Branch manager:** watches the queue and the statistics.

## Where and when
A busy bank branch on the first days of the month, when salaries are paid. Many customers arrive at the same time to deposit, withdraw, transfer money, or open accounts.

## The problem without the system
- A plain first-come-first-served line treats a 3-minute withdrawal and a 10-minute account opening the same way, so waiting is unpredictable.
- VIP customers wait in the same line as everyone else.
- The manager has no data on how long customers wait or how many were served.
- Records are lost when the day ends.

## How the user works with the system
1. The employee enters the customer's name, chooses the service and the segment (Private, Prime, Business or Standard), and ticks VIP if it applies. The segment only affects the order for VIP customers.
2. The employee clicks **Take Ticket**. The system gives the customer a ticket number, records the arrival time, and places the customer in the waiting queue according to priority.
3. The waiting list shows VIP customers first, ordered by segment (Private, then Prime, Business, Standard). All other customers keep their arrival order.
4. The system runs as a simulation: one second of real time equals one minute at the branch, and the manager can also press **Next Minute** to advance time manually. Each free teller takes the next customer in the queue. The screen shows which teller serves which ticket and how many minutes remain (Deposit 5, Withdrawal 3, Transfer 7, Account Opening 10).
5. When service ends, the customer is saved in the history file (`served_customers.txt`) and the teller becomes available for the next person.
6. The manager reads the statistics: customers waiting, customers served, and, once service has started, the average waiting time.
7. When the program closes, the current state is saved and restored the next time the program starts. If the saved file is damaged, the program warns the user and starts a new simulation.

## Result