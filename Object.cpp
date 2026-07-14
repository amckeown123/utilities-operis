using namespace std;

#include <iostream>
#include <list>
#include <vector>
#include <string>
#include <optional>
#include <functional>
#include <Object.h>

class Object {
	private:
	final void wait0(long timeoutMillis) throws InterruptedException;

	protected:
	virtual Object clone() throws CloneNotSupportedException = 0;

    virtual void finalize() throws Throwable  =0;

	public:
	Object() {}

	    final Class<?> getClass();


	    int hashCode;

	    public boolean equals(Object obj) {
	        return (this == obj);
	    }


	    string toString() {
	        return getClass().getName() + "@" + Integer.toHexString(hashCode());
	    }

	    virtual void notify() =0;
	    virtual void notifyAll() =0;

	    void wait() throws InterruptedException {
	        wait(0L);
	    }

	    void wait(long timeoutMillis) throws InterruptedException {
	        if (timeoutMillis < 0) {
	            throw new IllegalArgumentException("timeout value is negative");
	        }

	        if (Thread.currentThread() instanceof VirtualThread vthread) {
	            try {
	                wait0(timeoutMillis);
	            } catch (InterruptedException e) {
	                // virtual thread's interrupted status needs to be cleared
	                vthread.getAndClearInterrupt();
	                throw e;
	            }
	        } else {
	            wait0(timeoutMillis);
	        }
	    }

	    public final void wait(long timeoutMillis, int nanos) throws InterruptedException {
	        if (timeoutMillis < 0) {
	            throw new IllegalArgumentException("timeoutMillis value is negative");
	        }

	        if (nanos < 0 || nanos > 999999) {
	            throw new IllegalArgumentException(
	                                "nanosecond timeout value out of range");
	        }

	        if (nanos > 0 && timeoutMillis < Long.MAX_VALUE) {
	            timeoutMillis++;
	        }

	        wait(timeoutMillis);
	    }


	};
