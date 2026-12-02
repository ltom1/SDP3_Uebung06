#ifndef COLLECTION_H
#define COLLECTION_H

#include "PlaylistElement.h"

#include <memory>
#include <vector>

class Collection : public PlaylistElement
{
public:
	using SPtr = std::shared_ptr<Collection>;

	Collection(std::string const& name);

	void Accept(IPlaylistVisitor& visitor) const override;

	void Add(PlaylistElement::SPtr elem);

private:

	std::vector<PlaylistElement::SPtr> mElems;

public:

	
};


#endif