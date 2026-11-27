#include "WagonStack.h"

const int WagonStack::DEFAULT_CAPACITY;

WagonStack::WagonStack()
    : data(nullptr), capacity(0), top(-1)
{
    data = new int[DEFAULT_CAPACITY];
    capacity = DEFAULT_CAPACITY;
    top = -1;
    // TODO: Allocate an array of DEFAULT_CAPACITY wagons. The stack is empty.
}

WagonStack::~WagonStack()
{
    delete[] data;
    // TODO: Free the array.
}

WagonStack::WagonStack(const WagonStack &other)
    : data(nullptr), capacity(0), top(-1)
{   
    data = new int[other.capacity];
    for (int i = 0; i<=other.top ; i++){
        data[i]= other.data[i];
    }
    capacity = other.capacity;
    top = other.top;
    // TODO: Deep copy: an array of its own with other.capacity elements and the same wagons.
    
}

WagonStack &WagonStack::operator=(const WagonStack &other)
{   
    if(this == &other){
        return *this;
    }
    int* temp= data;
    data = new int[other.capacity];
    for (int i = 0; i<=other.top ; i++){
        data[i]= other.data[i];
    }
    capacity = other.capacity;
    top = other.top;
    
    // TODO: Deep copy. The old array must not leak, and s = s must change nothing.
    delete[] temp;
    
    return *this;
}

bool WagonStack::isEmpty() const
{   
    
    // TODO
    return top==-1;
}

int WagonStack::size() const
{
    // TODO
    return top+1;
}

void WagonStack::resize(int newCapacity)
{   
    int* temp= data;
    data = new int[newCapacity];
    for (int i = 0; i<=top ; i++){
        data[i]= temp[i];
    }
    capacity = newCapacity;
    delete[] temp;

    // TODO: A new array of newCapacity elements with the same wagons at the same indices.
    //  Delete the old array.
    
}

void WagonStack::push(int wagon)
{
    if(top+1 == capacity) //is fULL
    {
        resize(2 * capacity);
    }
    top++;
    data[top] =  wagon ;
    // TODO: If the array is full, resize(2 * capacity) first. Then put the wagon on top.
    
}

bool WagonStack::pop(int &out)
{   
    if (isEmpty()){
        return false;
    }
    out = data[top];
    top--;


    // TODO: Return false if empty. Otherwise write the top wagon into out and remove it.
    
    return true;
}

bool WagonStack::peek(int &out) const
{   
    if (isEmpty()){
        return false;
    }
     out = data[top];
    // TODO: Return false if empty. Otherwise write the top wagon into out.
    
    return true;
}

int WagonStack::get(int i) const
{   
    if (i>=0 && i<= top){
        return data[i];
    }
    // TODO: The i-th wagon from the BOTTOM (0 = bottom).
    
    return 0;
}

int WagonStack::indexOf(int wagon) const
{    
    
    for (int i =0 ; i<=top ; i++){
        if(data[i] == wagon){
            return i;
        }
        
    }
    // TODO: The position of the wagon from the BOTTOM, or -1 if it is not in the stack.
    
    return -1;
}

void WagonStack::clear()
{   
    top = -1 ;
    // TODO: Remove all wagons. The capacity does not change.
}
