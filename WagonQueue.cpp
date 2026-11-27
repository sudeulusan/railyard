#include "WagonQueue.h"

const int WagonQueue::DEFAULT_CAPACITY;

WagonQueue::WagonQueue()
    : data(nullptr), capacity(0), front(0), count(0)
{
    data = new int[DEFAULT_CAPACITY];
    capacity = DEFAULT_CAPACITY;
    front = 0;
    count = 0;
    // TODO: Allocate an array of DEFAULT_CAPACITY wagons. The queue is empty, front = 0.
}

WagonQueue::~WagonQueue()
{
    delete[] data;
    // TODO: Free the array.
}

WagonQueue::WagonQueue(const WagonQueue &other)
    : data(nullptr), capacity(0), front(0), count(0)
{   
    data = new int[other.capacity];
    for (int i= 0; i<other.count ; i++){
        data[i]=other.get(i);
    }
    capacity = other.capacity;
    front = 0;
    count = other.count;
    // TODO: Deep copy: an array of its own with other.capacity elements,
    //  the same wagons in the same order.
    
}

WagonQueue &WagonQueue::operator=(const WagonQueue &other)
{   
    if(this == &other ){
        return *this;
    }
    int* temp =data;
    data = new int[other.capacity];
    for (int i= 0; i<other.count ; i++){
        data[i]=other.get(i);
    }
    capacity = other.capacity;
    front = 0;
    count = other.count;
    delete[] temp;
    // TODO: Deep copy. The old array must not leak, and q = q must change nothing.
    
    return *this;
}

bool WagonQueue::isEmpty() const
{
    // TODO
    return count == 0;
}

int WagonQueue::size() const
{
    // TODO
    return count;
}

void WagonQueue::resize(int newCapacity)
{   
    int* temp= data;
    data = new int[newCapacity];
    for (int i = 0; i<count ; i++){
        data[i]= temp[(front + i) % capacity];
    }
    capacity = newCapacity;
    front = 0;
    delete[] temp;

    // TODO: A new array of newCapacity elements. Copy the wagons IN QUEUE ORDER
    //  to indices 0 .. count-1 and set front = 0. Delete the old array.
    
}

void WagonQueue::enqueue(int wagon)
{   
    if (count == capacity){
        resize(2 * capacity);
    }
    data[(front + count) % capacity] =wagon;
    count ++;
    // TODO: If the array is full, resize(2 * capacity) first.
    //  Then write the wagon at (front + count) % capacity.
    
}

bool WagonQueue::dequeue(int &out)
{   
    if (isEmpty()){
        return false;
    }
    out = data[front];
    front = (front +1)%capacity;
    count--;
    // TODO: Return false if empty. Otherwise write the front wagon into out
    //  and move front one step (circularly).
    
    return true;
}

bool WagonQueue::peek(int &out) const
{
    if (isEmpty()){
        return false;
    }
    out = data[front];

    // TODO: Return false if empty. Otherwise write the front wagon into out.
    
    return true;
}

int WagonQueue::get(int i) const
{
    if(i>=0 && i<count){
        return data[(front + i) % capacity];
    }
    // TODO: The i-th wagon from the FRONT (0 = front).
    
    return 0;
}

int WagonQueue::indexOf(int wagon) const
{   
    for (int i=0 ; i<count ; i++){
        if (get(i)==wagon){
            return i;
        }
    }
    // TODO: The position of the wagon from the FRONT, or -1 if it is not in the queue.
    
    return -1;
}

void WagonQueue::clear()
{
    count = 0;
    front = 0;
    // TODO: count = 0 and front = 0. The capacity does not change.
}
