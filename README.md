# Red-Black-Tree

This repository contains a C implementation of a **Red-Black Tree**, a self-balancing binary search tree. This data structure ensures that the worst-case time complexity for insertion, deletion, and search operations remains at **$O(\log n)$**, where 'n' is the number of nodes in the tree.

## What is a Red-Black Tree?

A Red-Black Tree is a special type of binary search tree where each node has an extra bit for storing its "color" (either red or black). By enforcing a set of specific properties, the tree maintains a balanced structure, preventing it from becoming skewed and ensuring efficient operations.

### Key Properties:

1.  Every node is either red or black.
2.  The root of the tree is always black.
3.  All leaves (NIL or NULL nodes) are considered black.
4.  If a node is red, then both of its children must be black.
5.  Every simple path from a given node to any of its descendant leaves contains the same number of black nodes.

## Algorithm Overview

This C implementation provides the core functionalities for a Red-Black Tree:

* **`search`**: Performs a standard binary search tree traversal to find a key.
* **`insert`**: Inserts a new node, initially colored **red**. After insertion, the tree is checked for any violations of the red-black properties. If a violation is found, the tree is rebalanced using a combination of:
    * **Rotations (Left and Right)**: Restructures subtrees to restore balance.
    * **Recoloring**: Changes the color of nodes to maintain the properties.
* **`delete`**: Removes a node from the tree. This is the most complex operation, as removing a node can violate multiple properties. The algorithm uses a series of rotations and recoloring steps to fix the tree and ensure it remains balanced.

This code handles dynamic memory allocation for nodes and implements the logic required to traverse and modify the tree while strictly adhering to the red-black properties.
