# Producer - Consumer in C (with Semaphores and Threads)

This project implements **Producer–Consumer synchronization problem** using **concurrent programming in C** with `pthread`, **semaphores**, and **mutexes (mutual exclusion)**.

The goal is to demonstrate how multiple threads can safely share a common resource—in this case, a **circular buffer (queue)**—while avoiding race conditions and ensuring proper coordination between the producer and the consumer.

---

## Program Structure

- **`MessageQueue`**: A struct representing the message queue. It contains:
  - A circular buffer (`int buffer[BUFFER_SIZE]`)
  - Input/output indexes (`in`, `out`)
  - Semaphores `empty` and `full`
  - A mutex to control exclusive access (`mutex`)
  - An additional mutex to prevent mixed `printf()` output between threads (`print_mutex`)

- **Producer**:
  - Generates 10 messages.
  - Writes into the buffer if space is available.
  - Notifies the consumer that a new message is available.

- **Consumer**:
  - Consumes 10 messages.
  - Reads from the buffer if messages are available.
  - Notifies the producer that a space is now free.

---

## Compilation & Execution

### Requirements

- A C compiler (e.g., `gcc`)
- `pthread` and `semaphore` libraries

### Compile

```bash
gcc producer_consumer.c -o producer_consumer -lpthread


