#include "SearchVisitor.h"
#include <ostream>

static auto constexpr cErrPattern = "Invalid search pattern";
static auto constexpr cErrOst     = "Bad ostream";

SearchVisitor::SearchVisitor(std::string const& searchPattern) :
	mSearchPattern{ searchPattern }
{
	if (searchPattern.empty()) throw std::invalid_argument(cErrPattern);
}

void SearchVisitor::Visit(Song const& song)
{
	if (song.GetName().contains(mSearchPattern)) mFound.insert(song.GetName());
}

void SearchVisitor::Visit(Album const& album)
{
	if (album.GetName().contains(mSearchPattern)) mFound.insert(album.GetName());
}

void SearchVisitor::Visit(Collection const& collection)
{
	if (collection.GetName().contains(mSearchPattern)) mFound.insert(collection.GetName());
}

void SearchVisitor::Leave(Album const& album)
{
}

void SearchVisitor::Leave(Collection const& collection)
{
}

void SearchVisitor::Print(std::ostream& ost) const
{
	if (!ost.good()) throw std::invalid_argument(cErrOst);

	for (auto const& name: mFound)
	{
		ost << name << std::endl;
	}

	if (!ost.good()) throw std::runtime_error(cErrOst);
}