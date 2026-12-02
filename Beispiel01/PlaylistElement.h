#ifndef PLAYLISTELEMENT_H
#define PLAYLISTELEMENT_H

#include "Object.h"

class IPlaylistVisitor;

#include <string>
#include <memory>

class PlaylistElement : public Object
{
public:
	using SPtr = std::shared_ptr<PlaylistElement>;

	std::string_view GetName() const;

	virtual void Accept(IPlaylistVisitor& visitor) const = 0;


protected:
	
	PlaylistElement(std::string const& name);

	

private:

	std::string const mName;
};


#endif