# Exercise: Parking Lot Control System (PLCS)

In this exercise we will implement a Parking Lot Control System that monitors a parking lot and grants access to cars wishing to enter and exit.

### Focus

* Thread synchronization with **mutexes** and **condition variables**
* Modeling real-world control logic with threads
* Handling resource constraints (limited parking spaces)

## Preparation

* You must have completed the exercise *Thread Synchronization tools*.
* Review the **Park-a-Lot 2000** example from the lecture as inspiration for interaction between cars and guards.
* Only **mutexes and condition variables** may be used in the solution — **semaphores are not allowed**.

## Approval

This exercise must be handed-in. The following requirements must be met:

* Use **mutexes** and **condition variables** (no semaphores).
* Provide working implementations of Activities 1 and 2.
* Provide an attempt for Activity 3 (completion not required).

You must hand-in a PDF on FeedbackFruits containing the following:
* Front page with group number and members plus **link to your gitlab repo**
* Design descriptions, diagrams and answers to questions in the exercise

Your Gitlab repository must contain:
* Code for your solution
* Makefile / CMakeLists.txt to build your project   

To have your hand-in approved you must also peer-review a fellow student's submission. You can find the review criteria at the end of this page. Your submission occupies 75% of the grade, the review 25%.

## The Park-a-lot 2000

The parking system is sketched in the figure below. Bar gates are located at the entrance and exit.

![](figures/plcs-sketch.jpg "Park-a-lot 2000 sketch")

The entry gate remains closed until an arriving car requests, and is granted access. Upon entry, the entry gate closes. When inside, the car is parked in a slot for a while. The exit gate remains closed until a leaving car requests, and is granted access to leave. When out, the exit gate closes again.  

---

## Activity 1: Designing the PLCS

*This activity focuses on designing the system for a single car.*

### Step 1: Sketching the design

* Each **car** is represented by a thread.
* The **entry gate** and **exit gate** are each represented by their own thread.
* Running the program with one car would therefore result in 3 threads.
* There are two ressources that must be guarded: *entry gate* and *exit gate*
* An arriving car requests permission to enter from the *entry gate*.
* An exiting car requests permission to exit from the *exit gate*.
* Gates should remain closed if no car is waiting.

**Task**

* Create an **activity diagram** that illustrates the flow of each thread and synchronization between them for one car repeatedly entering, staying for a while, and exiting.
* This cycle should repeat until the program is terminated.

---

## Activity 2: Implementing the PLCS

*This activity builds on the design and implements it in code.*

### Step 1: First step - Single car

* Implement your design so that one car can continuously enter, stay, and exit.
* Verify that the behavior matches your design.

### Step 2: Multiple cars - The grandiose test

* Extend your implementation to support **multiple cars**.
* Each car should wait a different amount of time inside the parking lot before exiting.
* For now, assume the parking lot has **unlimited capacity**.

**Questions**
* Did you need to use `std::condition_variable::notify_all()`? Why or why not?
* Cars may not hold the line (they can overtake each other). Why does this happen? Can you think of a way to enforce ordering?

---

## Activity 3: Extending PLCS with Limited Capacity

*This is a challenging extension where the parking lot has a maximum size. Use **time-boxing** for this exercise: do not spend excessive time stuck on it!*

Additional requirements are given:
* The entry gate of the PLCS must **not allow more cars than the maximum capacity**.
* Cars that arrive when the lot is full must **wait until a space is available**.
* When a car leaves, waiting cars must be notified and allowed to enter.

### Step 1: Design signalling scheme

* Design your signalling scheme carefully!

**Hint!** You must think carefully about the **condition variables**, their predicate, and when to signal waiting threads.


### Step 2: Implement and test your solution

* Implement the capacity-limited PLCS.
* Verify that waiting cars are granted entry once space becomes available.


## Peer-review Evaluation Criteria

During peer-reviewing, you will be evaluated according to this rubric.

| Goal                                       | Full fulfillment of goal                            | Partial fulfillment of goal                              | Insufficient fulfillment of goal                 |
|-------------------------------------------|---------------------------------------|---------------------------------------|------------------------------|
| Activity 1: Designing the PLCS | <ul><li> Correct usage of activity diagram semantics (or pseudo code) </li><li> Correct flow for Car </li><li> Correct flow for Entry Gate </li><li> Correct flow for Exit Gate </li><li> Correct synchronisation between threads </li></ul> | <ul><li> Some errors in diagram semantics (unclear pseudo code) </li><li> Some errors in flow descriptions </li><li> Some errors in synchronization  </li></ul>| <ul><li> Many errors in diagram semantics, diagram (or pseudo code) is hard to understand  </li><li> Flow descriptions are incomplete or very erroneous </li><li> Synchronization description is incomplete or very erroneous </li></ul>|
| Activity 2: Implementing the PLCS | <ul><li> Solution uses mutexes and condition variables </li><li> Uses synchronisation to safely let cars enter, stay, and exit  </li><li> Code builds and runs as expected </li><ul> | <ul><li> Only partial synchronisation, ex. Entry but not exit </li><li> Code builds and runs, but with minor deviations  </li><ul> | <ul><li> Insufficient synchronisation, ex. uses timing instead </li><li> Code builds and runs with more severe errors  </li><ul> |
| Activity 3.1: Limited Capacity Design| <ul><li> Sensible proposal of how to use signalling and synchronization primitives to represent fixed parking slot capacity </li><li> Correct flow for Car </li><li> Sensible flow of threads </li><li> Sensible synchronisation between threads </li></ul> | <ul><li> Use of signalling and synchronization primitives not thought through </li><li> Some errors in flow descriptions </li><li> Some errors in synchronization  </li></ul>| <ul><li> Use of  signalling and synchronization primitives is misunderstood </li><li> Flow descriptions are incomplete or very erroneous </li><li> Synchronization description is incomplete or very erroneous </li></ul>|
| Activity 3.2: Limited Capacity Implementation|<ul><li> Solution tries to use signalling/synchronization primitives to manage parking slots </li></ul> | <ul><li>Solution uses another method to manage parking slots </li></ul> | <ul><li> Does not give it a try... </li></ul>|
