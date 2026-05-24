#ifndef MY_DOUBLY_LINKED_LIST_HPP
#define MY_DOUBLY_LINKED_LIST_HPP

/*
 * Email: Daviduramirez27@gmail.com
 */

/* Teacher:
 * TODO: Implement DoublyLinkedList, its Node, and its Iterator!
 * 
 * I've left some methods filled out for you,
 * 	and stubbed out some structure, to reduce difficulty.
 * 
 * You may add helper methods as you see fit,
 * 	as long as you can still pass all unit tests.
 * 
 * Notice we're inside a namespace here.
 * The DLL is inside a namespace called DoublyLinkedList,
 * 	which is itself inside a namespace called CPSC131
 * This means, if you'd like to play around with your class later,
 * 	you'll need to access it like so:
 * ::CPSC131::DoublyLinkedList::DoublyLinkedList<int> list;
 * 
 * Look into main.cpp and CPP_Tests.cpp for examples of using
 * 	the DLL and your BookStore. But don't worry too much, as you
 * 	only need to implement these classes
 * (main and tests are already done for you)
 */


//
#include <iostream>
#include <stdlib.h>
#include <stdexcept>
#include <cstddef>


/**
 * Namespace for our classroom and DLL !
 */
namespace CPSC131::DoublyLinkedList
{
	/**
	 * Implement our DoublyLinkedList class !
	 */
	template <class T>
	class DoublyLinkedList
	{
		public:
			
			/**
			 * Node class, representing a single item in our linked list
			 */
			// TODO: Complete all class methods
			class Node
			{
				public:
					
					/// CTORS
					/// Member initialization lists?
					Node() : element_{}, prev_{nullptr}, next_{nullptr} {}
					Node(T element) : element_{element}, prev_{nullptr}, next_{nullptr} {}
					Node(T element, Node* prev, Node* next) : element_{element}, prev_{prev}, next_{next} {}
					
					/// Set the pointer to the previous element
					void setPrevious(Node* prev) {this->prev_ = prev;}
					
					/// Set the pointer to the previous element
					void setPrev(Node* prev) {this->prev_ = prev;}
					
					/// Get a pointer to the previous element
					Node* getPrevious()  {return this->prev_;}
					
					/// Get a pointer to the previous element
					Node* getPrev() {return this->prev_;}
					
					/// Set the pointer to the next node
					void setNext(Node* next) {this->next_ = next;}
					
					/// Get a pointer to the next node
					Node* getNext() {return this->next_;}
					
					/// Set the element this node holds
					void setElement(T element) {this->element_ = element;}
					
					/// Get the element this node holds
					///	YOUR WELCOME
					T& getElement() { return this->element_; }
					
					/// Return a reference to the element
					///	YOUR WELCOME
					T& operator*() { return this->element_; }
					
				private:
					T element_;
					Node* prev_;
					Node* next_;
			};
			
			/**
			 * Nested Iterator class.
			 * This allows user code to refer to the Iterator's type as:
			 * 
			 * CPSC131::DoublyLinkedList::DoublyLinkedList<int>::Iterator
			 * 
			 * (as opposed to specifying the template argument two times)
			 */
			class Iterator
			{
				public:
					
					///	Constructor that does nothing; YOUR WELCOME
					Iterator()
					{
						/// yw , thank you for that
					}
					
					///	Constructor taking a head and tail pointer; YOUR WELCOME
					Iterator(Node* head, Node* tail) : head_(head), tail_(tail)
					{
						this->cursor_ = this->end();	/// yw , what does yw mean?
					}
					
					///	Constructor taking a head, tail, and cursor pointer; YOUR WELCOME
					Iterator(Node* head, Node* tail, Node* cursor) : head_(head), tail_(tail), cursor_(cursor) {}
					
					///	Get a pointer to the head node, or end() if this list is empty
					Node* begin()
					{
						//	TODO: Your code here
						return this->head_;
					}
					
					///	Get a node pointer representing "end" (aka "depleted"). Probably want to just use nullptr.
					Node* end()
					{
						//	TODO: Your code here
						return nullptr;
					}
					
					///	Get the node to which this iterator is currently pointing
					Node* getCursor()
					{
						//	TODO: Your code here
						return this->cursor_;
					}
					
					///	Return true if this iterator has hit its end; false otherwise
					/// YOUR WELCOME
					bool isAtEnd()
					{
						return this->cursor_ == nullptr;
					}
					
					/**
					 * Assignment operator
					 * Return a copy of this Iterator, after modification
					 */
					Iterator& operator=(const Iterator& other)
					{
						//	TODO: Your code here
						this->head_ = other.head_;
						this->tail_ = other.tail_;
						this->cursor_ = other.cursor_;
						return *this;
					}
					
					///	Comparison operator
					bool operator==(const Iterator& other)
					{
						//	TODO: Your code here
						return this->cursor_ == other.cursor_;
					}
					///	Inequality comparison operator
					bool operator!=(const Iterator& other)
					{
						//	TODO: Your code here
						return this->cursor_ != other.cursor_;
					}
					
					/**
					 * Addition operator
					 */
					Iterator operator +(size_t add)
					{
						//	TODO: Your code here
						Iterator temp = *this;
						for (size_t i = 0; i < add && temp.cursor_ != nullptr; i++)
						{
							temp.cursor_ = temp.cursor_->getNext();
						}
						return temp;
					}
					
					/**
					 * Subtraction operator
					 */
					Iterator operator -(size_t subtract)
					{
						//	TODO: Your code here
						Iterator temp = *this;
						for (size_t i = 0; i < subtract && temp.cursor_ != nullptr; i++)
						{
							temp.cursor_ = temp.cursor_->getPrevious();
						}
						return temp;
					}
					
					/**
					 * Prefix increment operator
					 * Return a reference to this Iterator, after modification
					 */
					Iterator& operator++()
					{
						//	TODO: Your code here
						if (this->cursor_ != nullptr)
						{
							this->cursor_ = this->cursor_->getNext();
						}
						return *this;
					}
					
					/**
					 * Postfix increment
					 * Return a copy of this Iterator, BEFORE it was modified
					 */
					Iterator operator++(int)
					{
						//	TODO: Your code here
						Iterator temp = *this;
						++(*this);
						return temp;
					}
					
					/**
					 * Prefix decrement operator
					 * Return a reference to this Iterator, after modification
					 */
					Iterator& operator--()
					{
						//	TODO: Your code here
						if (this->cursor_ == nullptr)
						{
							this->cursor_ = this->tail_;
						}
						else
						{
							this->cursor_ = this->cursor_->getPrev();
						}
						return *this;
					}
					
					/**
					 * Postfix decrement operator
					 * Return a copy of this Iterator BEFORE it was modified
					 */
					Iterator operator--(int)
					{
						//	TODO: Your code here
						Iterator temp = *this;
						--(*this);
						return temp;
					}
					
					/**
					 * AdditionAssignment operator
					 * Return a copy of the current iterator, after modification
					*/
					Iterator operator +=(size_t add)
					{
						//	TODO: Your code here
						for (size_t i = 0; i < add && this->cursor_ != nullptr; i++)
						{
							this->cursor_ = this->cursor_->getNext();
						}
						return *this;
					}
					/**
					 * SubtractionAssignment operator
					 * Return a copy of the current iterator, after modification
					 */
					Iterator operator -=(size_t sub)
					{
						//	TODO: Your code here
						for (size_t i = 0; i < sub; i++)
						{
							if (this->cursor_ == nullptr)
							{
								this->cursor_ = this->tail_;
							}
							else
							{
								this->cursor_ = this->cursor_->getPrev();
							}
						}
						return *this;
					}
					
					/**
					 * AdditionAssignment operator, supporting positive or negative ints
					 */
					Iterator operator +=(int add)
					{
						//	TODO: Your code here
						if (add >= 0)
						{
							*this += static_cast<size_t>(add);
						}
						else
						{
							*this -= static_cast<size_t>(-add);
						}
						return *this;
					}
					
					/**
					 * SubtractionAssignment operator, supporting positive or negative ints
					 */
					Iterator operator -=(int subtract)
					{
						//	TODO: Your code here
						if (subtract >= 0)
						{
							*this -= static_cast<size_t>(subtract);
						}
						else
						{
							*this += static_cast<size_t>(-subtract);
						}
						return *this;
					}
					
					/**
					 * Dereference operator returns a reference to the ELEMENT contained with the current node
					 */
					T& operator*()
					{
						//	TODO: Your code here
						if (this->cursor_ == nullptr)
						{
							throw std::out_of_range("Iterator is at end");
						}
						return this->cursor_->getElement();
					}
				
				private:
					
					/// Pointer to the head node
					Node* head_ = nullptr;
					
					/// Pointer to the tail node
					Node* tail_ = nullptr;
					
					/**
					 * Pointer to the cursor node.
					 */
					Node* cursor_ = nullptr;
				
				friend class DoublyLinkedList;
			};
			
			/// Default constructor
			DoublyLinkedList()
			{
				//	TODO: Your code here
				this->head_ = nullptr;
				this->tail_ = nullptr;
				this->size_ = 0;
			}
			
			///	Copy Constructor
			DoublyLinkedList(const DoublyLinkedList& other)
			{
				//	TODO: Your code here
				this->head_ = nullptr;
				this->tail_ = nullptr;
				this->size_ = 0;
				Node* current = other.head_;
				while (current != nullptr)
				{
					this->push_back(current->getElement());
					current = current->getNext();
				}
			}
			
			/// DTOR
			~DoublyLinkedList()
			{
				//	TODO: Your code here
				this->clear();
			}
			
			/**
			 * Clear the list and assign the same value, count times.
			 * 
			 * Example:
			 *   T is an int
			 *   count is 5
			 *   value = 3
			 * 
			 * Our list would become:
			 *   {3, 3, 3, 3, 3}
			 */
			void assign(size_t count, const T& value)
			{
				//	TODO: Your code here
				this->clear();
				for (size_t i = 0; i < count; i++)
				{
					this->push_back(value);
				}
			}
			
			/**
			 * Clear the list and assign values from another list.
			 * The 'first' iterator points to the first item copied from the other list.
			 * The 'last' iterator points to the last item copied from the other list.
			 * 
			 * Example:
			 * 	Suppose we have a source list like {8, 4, 3, 2, 7, 1}
			 * 	Suppose first points to the 4 node
			 *	Suppose last points to the 7 node
			 * 	We should end up with our list becoming: {4, 3, 2, 7}
			 *
			 * If the user code sends out-of-order iterators,
			 * 	just copy from 'first' to the end of the source list
			 * 
			 * Example:
			 *  If we have the same source list {8, 4, 3, 2, 7, 1},
			 *  and first points to the 7 node,
			 *  and last points to the 4 node,
			 *  we would end up with: {7, 1}
			 */
			void assign(Iterator first, Iterator last)
			{
				//	TODO: Your code here
				this->clear();
				Iterator it = first;
				while (it.getCursor() != nullptr)
				{
					this->push_back(*it);
					if (it == last)
					{
						break;
					}
					++it;
				}
			}
			
			/// Return a pointer to the head node, if any
			Node* head() const
			{
				//	TODO: Your code here
				return this->head_;
			}
			
			/// Return a pointer to the tail node, if any
			Node* tail() const
			{
				//	TODO: Your code here
				return this->tail_;
			}
			
			/**
			 * Return an iterator that points to the head of our list
			 */
			Iterator begin() const
			{
				//	TODO: Your code here
				return Iterator(this->head_, this->tail_, this->head_);
			}
			
			/**
			 * Return an iterator that points to the last element (tail) of our list
			 */
			Iterator last() const
			{
				//	TODO: Your code here
				return Iterator(this->head_, this->tail_, this->tail_);
			}
			
			/**
			 * Should return an iterator that represents being past the end of our nodes,
			 * or just that we are finished.
			 * 
			 * You can make this a nullptr or use some other scheme of your choosing,
			 * 	as long as it works with the logic of the rest of your implementations.
			 */
			Iterator end() const
			{
				//	TODO: Your code here
				return Iterator(this->head_, this->tail_, nullptr);
			}
			
			/**
			 * Returns true if our list is empty
			 */
			bool empty() const
			{
				//	TODO: Your code here
				return this->size_ == 0;
			}
			
			/**
			 * Returns the current size of the list
			 * 
			 * Should finish in constant time!
			 * (keep track of the size elsewhere)
			 */
			size_t size() const
			{
				//	TODO: Your code here
				return this->size_;
			}
			
			/**
			 * Clears our entire list, making it empty
			 */
			void clear()
			{
				//	TODO: Your code here
				Node* current = this->head_;
				while (current != nullptr)
				{
					Node* next = current->getNext();
					delete current;
					current = next;
				}
				this->head_ = nullptr;
				this->tail_ = nullptr;
				this->size_ = 0;
			}
			
			/**
			 * Insert an element after the node pointed to by the pos Iterator
			 * 
			 * If the list is currently empty,
			 * 	ignore the iterator and just make the new node at the head/tail (list of length 1).
			 * 
			 * If the incoming iterator is this->end(),
			 *   insert the element as the new tail
			 * 
			 * Should return an iterator that points to the newly added node
			 */
			Iterator insert_after(Iterator pos, const T& value)
			{
				//	TODO: Your code here
				if (this->empty())
				{
					Node* newNode = new Node(value, nullptr, nullptr);
					this->head_ = newNode;
					this->tail_ = newNode;
					this->size_++;
					return Iterator(this->head_, this->tail_, newNode);
				}
				if (pos.getCursor() == nullptr)
				{
					return this->push_back(value);
				}
				Node* current = pos.getCursor();
				Node* nextNode = current->getNext();
				Node* newNode = new Node(value, current, nextNode);
				current->setNext(newNode);
				if (nextNode != nullptr)
				{
					nextNode->setPrev(newNode);
				}
				else
				{
					this->tail_ = newNode;
				}
				this->size_++;
				return Iterator(this->head_, this->tail_, newNode);
			}
			
			/**
			 * Insert a new element after the index pos.
			 * Should work with an empty list.
			 * 
			 * If the user attempts to insert to an index
			 * that is out of range (e.g., size=5 but index=13),
			 * just add to the end of the list.
			 * 
			 * Should return an iterator pointing to the newly created node
			*/
			Iterator insert_after(size_t pos, const T& value)
			{
				//	TODO: Your code here
				if (this->empty())
				{
					Node* newNode = new Node(value, nullptr, nullptr);
					this->head_ = newNode;
					this->tail_ = newNode;
					this->size_++;
					return Iterator(this->head_, this->tail_, newNode);
				}
				if (pos >= this->size_)
				{
					return this->push_back(value);
				}
				Node* current = this->head_;
				for (size_t i = 0; i < pos; i++)
				{
					current = current->getNext();
				}
				return this->insert_after(Iterator(this->head_, this->tail_, current), value);
			}
			
			/**
			 * Erase the node pointed to by the Iterator's cursor.
			 * 
			 * If the 'pos' iterator does not point to a valid node,
			 * 	throw an std::range_error
			 * 
			 * Return an iterator to the node AFTER the one we erased,
			 * 	or this->end() if we just erased the tail
			 */
			Iterator erase(Iterator pos)
			{
				//	TODO: Your code here
				Node* current = pos.getCursor();
				if (current == nullptr)
				{
					throw std::range_error("Cannot erase end iterator");
				}
				Node* prevNode = current->getPrev();
				Node* nextNode = current->getNext();
				if (prevNode != nullptr)
				{
					prevNode->setNext(nextNode);
				}
				else
				{
					this->head_ = nextNode;
				}
				if (nextNode != nullptr)
				{
					nextNode->setPrev(prevNode);
				}
				else
				{
					this->tail_ = prevNode;
				}
				delete current;
				this->size_--;
				return Iterator(this->head_, this->tail_, nextNode);
			}
			
			/**
			 * Add an element just after the one pointed to by the 'pos' iterator
			 * 
			 * Should return an iterator pointing to the newly created node
			 */
			Iterator push_after(Iterator pos, const T& value)
			{
				//	TODO: Your code here
				return this->insert_after(pos, value);
			}
			
			/**
			 * Add a new element to the front of our list.
			 */
			void push_front(const T& value)
			{
				//	TODO: Your code here
				Node* newNode = new Node(value, nullptr, this->head_);
				if (this->head_ != nullptr)
				{
					this->head_->setPrev(newNode);
				}
				else
				{
					this->tail_ = newNode;
				}
				this->head_ = newNode;
				this->size_++;
			}
			
			/**
			 * Add an element to the end of this list.
			 * 
			 * Should return an iterator pointing to the newly created node.
			 */
			Iterator push_back(const T& value)
			{
				//	TODO: Your code here
				Node* newNode = new Node(value, this->tail_, nullptr);
				if (this->tail_ != nullptr)
				{
					this->tail_->setNext(newNode);
				}
				else
				{
					this->head_ = newNode; // so glad this is copy paste of add to front but change head to tail.
				}
				this->tail_ = newNode;
				this->size_++;
				return Iterator(this->head_, this->tail_, newNode);
			}
			
			/**
			 * Remove the node at the front of our list
			 * 
			 * Should throw an exception if our list is empty
			 */
			void pop_front()
			{
				//	TODO: Your code here
				if (this->empty())
				{
					throw std::range_error("List is empty");
				}
				Node* temp = this->head_;
				this->head_ = this->head_->getNext();
				if (this->head_ != nullptr)
				{
					this->head_->setPrev(nullptr);
				}
				else
				{
					this->tail_ = nullptr;
					}
					delete temp;
					this->size_--;
			}
			
			/**
			 * Remove the node at the end of our list
			 * 
			 * Should throw an exception if our list is empty
			 */
			void pop_back()
			{
				//	TODO: Your code here
				if (this->empty())
				{
					throw std::range_error("List is empty");
				}
				Node* temp = this->tail_;
				this->tail_ = this->tail_->getPrev();
				if (this->tail_ != nullptr)
				{
					this->tail_->setNext(nullptr);
				}
				else
				{
					this->head_ = nullptr; // glad its just like add element part.
				}
				delete temp;
				this->size_--;
			}
			
			/**
			 * Return a reference to the element at the front.
			 * 
			 * Throw an exception if the list is empty
			 */
			T& front()
			{
				//	TODO: Your code here
				if (this->empty())
				{
					throw std::range_error("List is empty, add somthing");
				}
				return this->head_->getElement();
			}
			
			/**
			 * Return a reference to the element at the back.
			 * 
			 * Throw an exception if the list is empty
			 */
			T& back()
			{
				//	TODO: Your code here
				if (this->empty())
				{
					throw std::range_error("List is empty, add somthing");
				}
				return this->tail_->getElement();
			}
			
			/**
			 * Return the element at an index
			 * 
			 * Should throw a range_error is out of bounds
			 */
			T& at(size_t index)
			{
				//	TODO: Your code here
				if (index >= this->size_)
				{
					throw std::range_error("Index out of bounds");
				}
				Node* current = this->head_;
				for (size_t i = 0; i < index; i++)
				{
					current = current->getNext();
				}return current->getElement();
			}
			
			/**
			 * Reverse the current list
			 */
			void reverse()
			{
				//	TODO: Your code here
				Node* current = this->head_;
				Node* temp = nullptr;
				while (current != nullptr)
				{
					temp = current->getPrev();
					current->setPrev(current->getNext());
					current->setNext(temp);
					current = current->getPrev();
				}
				temp = this->head_;
				this->head_ = this->tail_;
				this->tail_ = temp;
			}
			
			/**
			 * I bet you're happy I'm not making you do this.
			 * No tests will be run against this function,
			 * 	but feel free to try it out, as a challenge!
			 * 
			 * If I were doing this and didn't care too much for efficiency,
			 * 	I would probably create an extra helper function to swap two
			 * 	positions in the current list.
			 * Then I would simply sweep through the list and perform
			 *  the bubble-sort algorithm. Perhaps selection sort.
			 * 
			 * If you want a huge challenge, try implementing quicksort.
			 * 
			 * (but again, don't worry about this method; it will not be tested)
			 */
			void sort()
			{
				//	TODO: Your code here
			}
			
			/**
			 * Assignment operator
			 * 
			 * Clear this list and fill it with the others' values
			 * (by value, not by reference)
			 * 
			 * Return a reference to this list
			 */
			DoublyLinkedList<T>& operator =(const DoublyLinkedList<T>& other)
			{
				//	TODO: Your code here
				if (this == &other)
				{
					return *this;
				}
				this->clear();
				Node* current = other.head_;
				while (current != nullptr)
				{
					this->push_back(current->getElement());
					current = current->getNext();
				}
				return *this;
			}
			
			/**
			 * Return true if the lists are "equal"
			 * 
			 * "Equal" here is defined as:
			 * - Same size
			 * - Elements at the same indexes would return true for their own comparison operators
			 * 
			 * In other words: "They contain all the same values"
			 * (no need for their pointers or addresses to be the same)
			 */
			bool operator ==(DoublyLinkedList<T>& other)
			{
				//	TODO: Your code here
				if (this->size_ != other.size_)
				{
					return false;
				}
				Node* current1 = this->head_;
				Node* current2 = other.head_;
				while (current1 != nullptr && current2 != nullptr)
					{
						if (current1->getElement() != current2->getElement())
						{
							return false;
						}
						current1 = current1->getNext();
						current2 = current2->getNext();
					}
					return true;
			}
			
			/**
			 * Return true if the lists are "not equal"
			 * 
			 * See the operator== stub for definition of "equal"
			 */
			bool operator !=(DoublyLinkedList<T>& other)
			{
				//	TODO: Your code here
				return !(*this == other);
			}
			
		private:
			
			Node* head_ = nullptr;
			Node* tail_ = nullptr;
			size_t size_ = 0;
	};
}

#endif
