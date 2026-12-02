#include "Collection.h"
#include "IPlaylistVisitor.h"
Collection::Collection(std::string const& name) :
	PlaylistElement { name }
{}

void Collection::Accept(IPlaylistVisitor& visitor) const
{
	visitor.Visit(std::make_shared<Collection>(*this));

	for (auto elem : mElems)
	{
		elem->Accept(visitor);
	}
}

void Collection::Add(PlaylistElement::SPtr song)
{
	mElems.emplace_back(song);
}
