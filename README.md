# URL Scheduler

This project implements a URL scheduler designed to organize and prioritize web addresses based on their host and directory depth (hierarchy). Developed as part of a practical assignment at the **Universidade Federal de Minas Gerais (UFMG)**, the system uses a **depth-fish** strategy where hosts are processed in order of arrival, and their respective URLs are ordered by their folder level.

---

## Overview

The scheduler manages URLs by grouping them under specific hosts. It ensures that all URLs associated with one host are processed (scheduled) before moving on to the next host in the queue. The project focuses on the HTTP protocol and specifically targets HTML pages.

## Features

* 
**Hierarchical Sorting:** URLs are automatically ordered within each host based on the number of directory slashes (`/`).


* 
**Host Management:** Hosts are managed using a FIFO (First In, First Out) queue.


* 
**URL Cleaning:** Automatically handles URL normalization by removing fragments, trailing slashes, and "www" prefixes.


* 
**Robustness:** Utilizes custom assertion strategies (`avisoAssert` and `erroAssert`) to handle execution errors and prevent segmentation faults.


* 
**Flexible Scheduling:** Supports scheduling all URLs, a specific quantity across hosts, or a specific quantity for a single host.



## 🛠 Tech Stack

| Category | Technology |
| --- | --- |
| **Language** | C++ 

 |
| **Compiler** | G++ (GNU Compiler Collection) 

 |
| **Data Structures** | Custom Linked Lists and Queues 

 |
| **Libraries** | <br>`fstream` (File I/O), `regex` (URL validation) 

 |

## Installation & Execution

### Compilation

The project uses a `Makefile` for streamlined compilation. Navigate to the project root directory and run:

```bash
make all

```

* Object files will be stored in the `/obj` folder.


* The executable `escalonador` will be created in the `/bin` folder.



### Running the Program

To execute the scheduler, provide an input file containing the commands:

```bash
./bin/escalonador entrada.txt

```

* 
**Input:** A text file with the sequence of commands.


* 
**Output:** The program generates a file named `entrada-out.txt` in the same directory as the input file.



## Supported Commands

* 
`ADD_URLS <quantity>`: Adds the specified number of URLs to the scheduler.


* 
`ESCALONA_TUDO`: Schedules and prints all URLs currently in the system.


* 
`ESCALONA <quantity>`: Schedules a specific number of URLs.


* 
`ESCALONA_HOST <host> <quantity>`: Schedules URLs from a specific host.


* 
`VER_HOST <host>`: Displays all URLs for a specific host in priority order.


* 
`LISTA_HOSTS`: Lists all hosts in the order they were added.


* 
`LIMPA_TUDO`: Deletes all hosts and URLs from the system.



---