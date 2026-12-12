#ifndef ADMINNODE_H
#define ADMINNODE_H

#include "Admin.h"
#include "LinkedList.h"

// Compatibility alias: all entities use the same generic node.
using AdminNode = LinkedListNode<Admin>;

#endif
