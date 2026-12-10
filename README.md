# Noah-s-Ark-Project
Noah's Ark CIS 142 - Assignment #8 

**1. What Does the Program Do?**
   
The user/player oversees an animal population aboard an ark for 36 months while navigating unpredictable environmental conditions, animal health fluctuations, reproduction, and population limitations.

The simulation begins with 12 animals, consisting of one male and one female from each of the six animal species.

As each month passes, the animals age, experience changes in health, reproduce, and encounter randomly occurring environmental events. The objective is to successfully complete 36 months without allowing any of the six original species to go extinct while maintaining a maximum population capacity of 50 animals.

**2. What Features Did I Add?**

**Randomized Animal Health**

A health system in which every animal begins with 100 health points. Each month, an animal's health randomly increases or decreases by one to four points. An animal's health cannot exceed 100 or fall below zero. Once an animal's health reaches zero, it is considered deceased and is removed from the inventory. This feature simulates the unpredictable health conditions animals may experience during a long journey at sea. 
**
Random Environmental Events and Natural Disasters**

I added randomly occurring environmental events that can positively or negatively impact the animal population. Each month, the program generates a random number to determine which event occurs.

i.e. 

  Hurricane - Animals lose 10 health points 
  Disease outbreak - Animals have 33% of losing 15 points 

**Animal Reproduction**

I created a reproduction system based on the reproductive cycles assigned to mammals, birds, and fish. When a living female reaches a reproductive month, the program searches the animal inventory for a living male of the same species. If a compatible mating partner is found and sufficient population capacity is available, a newborn animal is created.

Each newborn receives:
  - The species and category of its mother.
  - A randomly assigned sex.
  - An initial age of zero months.
  - An initial health of 100 points.
  - The reproductive cycle associated with its animal category.
  - Newborn animals are stored in a temporary linked list before being transferred into the main inventory.

  - 
**Maximum Population Capacity**

The assignment required a max population capacity of 50 animals to complete the simulation. Before allowing reproduction, the program checks the current population and the number of newborn animals awaiting addition to the inventory. Once the maximum capacity is reached, reproduction is prevented until space becomes available.

**Animal Mortality and Species Extinction**

I created a system that automatically removes dead animals from the inventory and tracks the cumulative number of animal deaths. The program also checks whether each of the six original species still has at least one living member. If any species goes extinct, the simulation immediately ends in defeat.

**Formatted Animal Inventory and Statistics**

I created a formatted table to improve the readability of the animal inventory. The table displays each animal's species, category, sex, age, health, reproduction cycle, and whether it is currently in heat.

    
I also implemented a statistics system that tracks:
  - Months elapsed
  - Male and female populations
  - Total living animals
  - Total animal deaths
  - Females currently in heat
  - Successful mating matches
  - Total newborn animals
  - Current population relative to maximum capacity
    
These statistics allow the user to monitor population changes throughout the simulation.

**Save and Load Functionality**

I created a save and load system that allows users to preserve their progress and resume the simulation at a later time. The save function stores the animal inventory, individual animal characteristics, elapsed months, and simulation statistics in a text file named arksave.txt. The load function reads and validates the saved information before reconstructing the animal objects and restoring the previous simulation. Error handling is included to prevent unreadable or invalid saved data from replacing the current simulation.
    
**Victory and Defeat Conditions**

I established two primary outcomes for the simulation:
  
    Victory: Successfully completing 36 months without any of the six original species going extinct.
    Defeat: At least one of the six original species goes extinct.
    
The user can also voluntarily terminate the simulation at any point.

**User Input Validation**

I incorporated input validation to prevent invalid menu selections from disrupting the program. If the user enters an invalid integer or non-integer value, the program displays an error message and allows the user to enter another selection.
    
**3. What Should I Expect From the Program?**

Upon execution, the program displays a welcome message explaining the objective of the simulation, the maximum population capacity, and the initial animal inventory.
  
Every time the user advances the simulation by one month, the program performs the following operations:

  - Increases the number of elapsed months.
  - Increases the age of every animal by one month.
  - Randomly increases or decreases animal health.
  - Generates a random environmental event.
  - Removes deceased animals from the inventory.
  - Checks whether any species has gone extinct.
  - Identifies eligible females and compatible mating partners.
  - Allows reproduction if sufficient population capacity is available.
  - Checks whether the victory condition has been achieved.
  - If extinction occurs, the simulation ends before reproduction takes place.

Due to the randomized nature of the simulation, the user should expect potentially different outcomes each time the program is executed. Some simulations may experience significant population growth, while others may experience population decline due to natural disasters, disease, or deteriorating animal health.

Upon termination, the program displays the final animal inventory, cumulative population statistics, and the outcome of the simulation.

**4. Main Menu**

The interactive menu allows the user to control the progression of the simulation.

Menu 

**1. Let another month pass**

Advances the simulation by one month and performs all monthly animal operations.
  
**2. Check animal inventory**

Displays the current animal inventory and population statistics without advancing the simulation.
  
**3. Save game**

Saves the current simulation progress to arksave.txt.
  
**4. Load game**

Restores a previously saved simulation after validating the saved information.

**5. Quit**

Terminates the simulation and displays the final inventory and statistics.

 
 


