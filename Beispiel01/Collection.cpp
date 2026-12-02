#include "Collection.h"
Collection::Collection(std::string const& name) :
	PlaylistElement { name }
{
}

void Collection::Accept(IPlaylistVisitor& visitor) const
{
}

void Collection::Add(PlaylistElement::SPtr song)
{
}
