# Project 2 - Hash Me if you Can!

## Description
Project 2 compares different data structures to
visualize which one is faster or slowerr
- Vector
- List
- Hash Table 
- AVL Tree

## How to Compile
g++ main.cpp Item.cpp Compare.cpp ItemGenerator.cpp -std=c++17 -o main

## How to Run
./main

## Issues:
-Having trouble to compile the program (Fixed)
-Miss Linkers such as missing "COmpareItemName", "Item generator (Fixed)
- watch out for class templates. hpp files are for decarations, cpp are for implemetation (Learned)
Now that I know that my HashInventory is slow because in the contain() function i wrote the 
code to be O(n) not O(1). So I make the code to run fully O(1) is the fastest excetution time.


## Results:

## First attempt:
Testing n = 1000
Vector average contains: 22.635 us
List average contains: 36.95 us
Hash average contains: 38.705 us
Tree average contains: 26.03 us
---------------------------
Query(Name) Vector: 574.7 us
Query(Name) List: 694.1 us
Query(Name) Hash: 389 us
Query(Name) Tree: 496.1 us
---------------------------
Query(Weight) Vector: 43.8 us
Query(Weight) List: 47.2 us
Query(Weight) Hash: 55.2 us
Query(Weight) Tree: 1.4 us
---------------------------
Testing n = 2000
Vector average contains: 43.565 us
List average contains: 71.225 us
Hash average contains: 83.045 us
Tree average contains: 70.16 us
---------------------------
Query(Name) Vector: 533.7 us
Query(Name) List: 677.7 us
Query(Name) Hash: 622.1 us
Query(Name) Tree: 764.3 us
---------------------------
Query(Weight) Vector: 101.5 us
Query(Weight) List: 128.3 us
Query(Weight) Hash: 142.4 us
Query(Weight) Tree: 3.6 us
---------------------------
Testing n = 4000
Vector average contains: 74.165 us
List average contains: 147.34 us
Hash average contains: 168.725 us
Tree average contains: 118.425 us
---------------------------
Query(Name) Vector: 1037.6 us
Query(Name) List: 1294.3 us
Query(Name) Hash: 2494.3 us
Query(Name) Tree: 1841.2 us
---------------------------
Query(Weight) Vector: 251.5 us
Query(Weight) List: 232.1 us
Query(Weight) Hash: 275 us
Query(Weight) Tree: 3.9 us
---------------------------
Testing n = 8000
Vector average contains: 160.485 us
List average contains: 270.915 us
Hash average contains: 302.99 us
Tree average contains: 289.77 us
---------------------------
Query(Name) Vector: 3928.3 us
Query(Name) List: 3627.9 us
Query(Name) Hash: 3278.4 us
Query(Name) Tree: 1603.3 us
---------------------------
Query(Weight) Vector: 304.8 us
Query(Weight) List: 437.2 us
Query(Weight) Hash: 664.1 us
Query(Weight) Tree: 14 us
---------------------------

## Second attempt:
Testing n = 1000
Vector average contains: 15.765 us
List average contains: 26.1 us
Hash average contains: 29.655 us
Tree average contains: 17.51 us
---------------------------
Query(Name) Vector: 203.6 us
Query(Name) List: 344.6 us
Query(Name) Hash: 269.4 us
Query(Name) Tree: 232 us
---------------------------
Query(Weight) Vector: 36.1 us
Query(Weight) List: 40.9 us
Query(Weight) Hash: 53.2 us
Query(Weight) Tree: 1.3 us
---------------------------
Testing n = 2000
Vector average contains: 20.775 us
List average contains: 37.78 us
Hash average contains: 52.38 us
Tree average contains: 41.525 us
---------------------------
Query(Name) Vector: 254.1 us
Query(Name) List: 318.7 us
Query(Name) Hash: 337.7 us
Query(Name) Tree: 322.9 us
---------------------------
Query(Weight) Vector: 49.6 us
Query(Weight) List: 58 us
Query(Weight) Hash: 70.5 us
Query(Weight) Tree: 1.5 us
---------------------------
Testing n = 4000
Vector average contains: 42.905 us
List average contains: 88 us
Hash average contains: 106.25 us
Tree average contains: 79.42 us
---------------------------
Query(Name) Vector: 521.3 us
Query(Name) List: 601.6 us
Query(Name) Hash: 1373.9 us
Query(Name) Tree: 1052 us
---------------------------
Query(Weight) Vector: 95.4 us
Query(Weight) List: 102.4 us
Query(Weight) Hash: 146.8 us
Query(Weight) Tree: 1.5 us
---------------------------
Testing n = 8000
Vector average contains: 110.63 us
List average contains: 212.26 us
Hash average contains: 402.69 us
Tree average contains: 303.5 us
---------------------------
Query(Name) Vector: 2000.7 us
Query(Name) List: 2182.1 us
Query(Name) Hash: 2587.1 us
Query(Name) Tree: 1483.8 us
---------------------------
Query(Weight) Vector: 193.9 us
Query(Weight) List: 315.4 us
Query(Weight) Hash: 428.9 us
Query(Weight) Tree: 8 us
---------------------------

## Third attempt:
Testing n = 1000
Vector average contains: 14.835 us
List average contains: 20.95 us
Hash average contains: 27.55 us
Tree average contains: 15.265 us
---------------------------
Query(Name) Vector: 142.8 us
Query(Name) List: 230.8 us
Query(Name) Hash: 236.2 us
Query(Name) Tree: 247.7 us
---------------------------
Query(Weight) Vector: 38 us
Query(Weight) List: 37.7 us
Query(Weight) Hash: 44.6 us
Query(Weight) Tree: 1.8 us
---------------------------
Testing n = 2000
Vector average contains: 21.24 us
List average contains: 37.175 us
Hash average contains: 52.57 us
Tree average contains: 39.545 us
---------------------------
Query(Name) Vector: 275.8 us
Query(Name) List: 343.3 us
Query(Name) Hash: 345.2 us
Query(Name) Tree: 328 us
---------------------------
Query(Weight) Vector: 55.3 us
Query(Weight) List: 62.7 us
Query(Weight) Hash: 78.9 us
Query(Weight) Tree: 1.8 us
---------------------------
Testing n = 4000
Vector average contains: 42.905 us
List average contains: 86.835 us
Hash average contains: 110.35 us
Tree average contains: 97.615 us
---------------------------
Query(Name) Vector: 519.6 us
Query(Name) List: 612 us
Query(Name) Hash: 1389.4 us
Query(Name) Tree: 1199.8 us
---------------------------
Query(Weight) Vector: 114.2 us
Query(Weight) List: 127.2 us
Query(Weight) Hash: 158.3 us
Query(Weight) Tree: 1.7 us
---------------------------
Testing n = 8000
Vector average contains: 101.44 us
List average contains: 215.34 us
Hash average contains: 261.745 us
Tree average contains: 190.515 us
---------------------------
Query(Name) Vector: 1595.3 us
Query(Name) List: 2087.5 us
Query(Name) Hash: 2556.7 us
Query(Name) Tree: 1314.1 us
---------------------------
Query(Weight) Vector: 206.1 us
Query(Weight) List: 313.1 us
Query(Weight) Hash: 374.2 us
Query(Weight) Tree: 8.2 us
---------------------------

## Fourth attempt:
Testing n = 1000
Vector average contains: 15.085 us
List average contains: 23.795 us
Hash average contains: 25.77 us
Tree average contains: 19.855 us
---------------------------
Query(Name) Vector: 195.2 us
Query(Name) List: 296.2 us
Query(Name) Hash: 270.6 us
Query(Name) Tree: 178.9 us
---------------------------
Query(Weight) Vector: 38 us
Query(Weight) List: 37.5 us
Query(Weight) Hash: 45.2 us
Query(Weight) Tree: 1.1 us
---------------------------
Testing n = 2000
Vector average contains: 22.965 us
List average contains: 40.68 us
Hash average contains: 56.515 us
Tree average contains: 43.56 us
---------------------------
Query(Name) Vector: 314.2 us
Query(Name) List: 415.1 us
Query(Name) Hash: 366.4 us
Query(Name) Tree: 323.3 us
---------------------------
Query(Weight) Vector: 49.3 us
Query(Weight) List: 55.1 us
Query(Weight) Hash: 70.5 us
Query(Weight) Tree: 1.5 us
---------------------------
Testing n = 4000
Vector average contains: 48.88 us
List average contains: 89.28 us
Hash average contains: 113.52 us
Tree average contains: 76.355 us
---------------------------
Query(Name) Vector: 601 us
Query(Name) List: 833.4 us
Query(Name) Hash: 1544.5 us
Query(Name) Tree: 1158.5 us
---------------------------
Query(Weight) Vector: 110.5 us
Query(Weight) List: 118.4 us
Query(Weight) Hash: 163.9 us
Query(Weight) Tree: 2.2 us
---------------------------
Testing n = 8000
Vector average contains: 142.615 us
List average contains: 283.095 us
Hash average contains: 333.135 us
Tree average contains: 201.57 us
---------------------------
Query(Name) Vector: 1962 us
Query(Name) List: 2330.4 us
Query(Name) Hash: 2375 us
Query(Name) Tree: 1436 us
---------------------------
Query(Weight) Vector: 204.5 us
Query(Weight) List: 277.7 us
Query(Weight) Hash: 438.7 us
Query(Weight) Tree: 10.2 us
---------------------------

## Fifth attempt
Testing n = 1000
Vector average contains: 20.535 us
List average contains: 33.665 us
Hash average contains: 0.055 us
Tree average contains: 19.495 us
---------------------------
Query(Name) Vector: 157.7 us
Query(Name) List: 230.4 us
Query(Name) Hash: 198.7 us
Query(Name) Tree: 173.7 us
---------------------------
Query(Weight) Vector: 32.4 us
Query(Weight) List: 54.4 us
Query(Weight) Hash: 57.4 us
Query(Weight) Tree: 1.5 us
---------------------------
Testing n = 2000
Vector average contains: 20.675 us
List average contains: 40.775 us
Hash average contains: 0.055 us
Tree average contains: 174.595 us
---------------------------
Query(Name) Vector: 260.1 us
Query(Name) List: 327.4 us
Query(Name) Hash: 368.2 us
Query(Name) Tree: 2068.3 us
---------------------------
Query(Weight) Vector: 75.2 us
Query(Weight) List: 68 us
Query(Weight) Hash: 86.9 us
Query(Weight) Tree: 1.8 us
---------------------------
Testing n = 4000
Vector average contains: 44.37 us
List average contains: 308.87 us
Hash average contains: 3.405 us
Tree average contains: 220.02 us
---------------------------
Query(Name) Vector: 718 us
Query(Name) List: 1357.8 us
Query(Name) Hash: 3102.7 us
Query(Name) Tree: 1138.5 us
---------------------------
Query(Weight) Vector: 109.5 us
Query(Weight) List: 128.1 us
Query(Weight) Hash: 173.7 us
Query(Weight) Tree: 2.1 us
---------------------------
Testing n = 8000
Vector average contains: 104.105 us
List average contains: 410.04 us
Hash average contains: 0.07 us
Tree average contains: 187.865 us
---------------------------
Query(Name) Vector: 2032.4 us
Query(Name) List: 4026.4 us
Query(Name) Hash: 5333.7 us
Query(Name) Tree: 1618.9 us
---------------------------
Query(Weight) Vector: 466.7 us
Query(Weight) List: 751.5 us
Query(Weight) Hash: 550.9 us
Query(Weight) Tree: 27.3 us

## Analysis:
Vector increases consistently, while list is slower 
than vector. Third, is not fast and Tree grows while 
being monitor

Vector and list are O(n)
Tree is O(log n)
Has is O(1)

Expected Hash to be the fastest but my hash is apprently slower
Possible explantions might be a hash function for Item is poor
Collisions, and objects overstacking eachother.

Best result is in query weight that occur when n = 8000
-Query(Weight) Vector: 193.9 us
-Query(Weight) List: 315.4 us
-Query(Weight) Hash: 428.9 us
-Query(Weight) Tree: 8 us

Tree is the fastest because it can search/insert and delete 
efficient, no hash collisions and ordered Data, and skipping nodes of the tree

Query by name is slow because of no order data.

Now that my previous expirement had debunked now it is hast tables that can search item the fastes due to o(1) complexity
However they perform poorly when is a long range.
When there is long range use tree because the performance is
fastes for long range queries.