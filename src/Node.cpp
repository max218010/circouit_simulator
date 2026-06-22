#include "Node.h"
#include "Observer.h"

void Node::notify(int value) {
    for (auto& observer : observers)
        observer->update(identifier, value);
}
