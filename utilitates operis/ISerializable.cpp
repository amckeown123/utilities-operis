using namespace std;

#include <iostream>
#include <list>
#include <vector>
#include <string>
#include <optional>
#include <functional>

class ISerializable {

public:

	virtual void serializer() = 0;

	virtual void deserializer() = 0;

	// Virtual destructor is crucial for proper cleanup of derived objects
	    virtual ~ISerializable() {}

};
