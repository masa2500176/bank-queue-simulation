## Use Case Scenarios

### Scenario 1: Salary-day rush

**Actor:** Bank branch staff (the person at the computer next to the tellers)

**Situation:** It is the first day after salaries are paid. Many customers arrive at the same time for deposits, withdrawals and transfers, and 3 tellers cannot serve them all at once.

**Steps:**
1. The staff member types each customer's name, chooses the service and segment, and presses **Take Ticket**.
2. Each customer gets a ticket number and joins the waiting line.
3. The staff member presses **Next Minute** (or **Start** so the timer moves time by itself).
4. Free tellers take the customers at the front of the line. Each service takes its own time: Deposit 5 minutes, Withdrawal 3, Transfer 7, Account Opening 10.
5. The screen shows who is waiting, what each teller is doing, and the average wait.

**Result:** Customers are served in a fair order, and the staff can see how busy the branch is.

### Scenario 2: VIP client arrives while all tellers are busy

**Actor:** Bank branch staff

**Situation:** All 3 tellers are busy and several normal customers are waiting. A Private (VIP) client walks in.

**Steps:**
1. The staff member enters the client's name, ticks **VIP**, chooses the segment Private, and presses **Take Ticket**.
2. The priority queue gives a VIP the priority equal to the segment number (Private 1, Prime 2, Business 3, Standard 4). Normal customers get priority 5.
3. The smaller number is served first, so the VIP is placed in front of all normal customers. Customers with the same priority keep their arrival order.
4. At the next free teller, the VIP is served first.

**Example:** Ali, Hana and Omar (normal) are waiting. Sara (Business, VIP) and Mona (Private, VIP) arrive. The line becomes: Mona, Sara, Ali, Hana, Omar.

**Result:** VIP clients wait less, and normal customers are still served in the order they came.

### Scenario 3: Manager checks waiting times and trains new staff

**Actor:** Branch manager

**Situation:** The manager wants to know whether 3 tellers are enough, and wants new employees to practice without real customers.

**Steps:**
1. The manager presses **Reset** to start a clean simulation.
2. The manager adds a set of test customers and runs the simulation minute by minute.
3. The manager reads the statistics: customers served, customers waiting, and the average waiting time.
4. The simulation state is saved when the window is closed and loaded again at the next start. Finished customers are written to a log file (`served_customers.txt`).

**Result:** The manager can judge the staffing level from the numbers, and new staff can learn how the ticket system works with no risk.
