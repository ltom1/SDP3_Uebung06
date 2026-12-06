#include "Collection.h"
#include "IPlaylistVisitor.h"
#include <stdexcept>

static auto constexpr cErrNullptr = "Provided PlaylistElement was nullptr";

Collection::Collection(std::string const& name) :
	PlaylistElement { name }
{}

void Collection::Accept(IPlaylistVisitor& visitor) const
{
	visitor.Visit(*this);

	for (auto const& elem : mElems)
	{
		if (!elem) continue; // Should not happen.

		elem->Accept(visitor);
	}
	visitor.Leave(*this);
}

void Collection::Add(PlaylistElement::SPtr elem)
{
	if (!elem) throw std::invalid_argument(cErrNullptr);

	mElems.emplace_back(std::move(elem));
}
