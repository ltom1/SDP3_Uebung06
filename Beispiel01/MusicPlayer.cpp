#include "MusicPlayer.h"
#include "PrintVisitor.h"
#include "SearchVisitor.h"
#include "AccumulateVisitor.h"
#include <algorithm>
#include <stdexcept>

static auto constexpr cErrNullptr    = "Provided PlaylistElement was nullptr";
static auto constexpr cErrNotFound   = "PlaylistElement not found";
static auto constexpr cErrOstream    = "Bad ostream";

void MusicPlayer::Add(PlaylistElement::SPtr elem)
{
	if (!elem) throw std::invalid_argument(cErrNullptr);

	mElems.emplace_back(std::move(elem));
}

void MusicPlayer::Remove(PlaylistElement::SPtr elem)
{
	if (std::erase(mElems, elem) == 0) throw std::runtime_error(cErrNotFound);
}

void MusicPlayer::Play(std::ostream& ost) const
{
	if (!ost.good()) throw std::invalid_argument(cErrOstream);

	PrintVisitor pv{ ost };
	for (auto const& elem : mElems)
	{
		if (!elem) continue; // Should not happen.
		elem->Accept(pv);
	}
}

void MusicPlayer::Search(std::string const& searchPattern, std::ostream& ost) const
{
	if (!ost.good()) throw std::invalid_argument(cErrOstream);

	SearchVisitor sv{ searchPattern };
	for (auto const& elem : mElems)
	{
		if (!elem) continue; // Should not happen.
		elem->Accept(sv);
	}

	ost << "Search for \"" << searchPattern << "\": Found medias:" << std::endl;
	if (!ost.good()) throw std::runtime_error(cErrOstream);
	sv.Print(ost);
}

size_t MusicPlayer::GetDuration() const
{
	AccumulateVisitor am;

	for (auto const& elem : mElems)
	{
		if (!elem) continue; // Should not happen.
		elem->Accept(am);
	}
	
	return am.GetDuration();
}

size_t MusicPlayer::GetDuration(PlaylistElement const& elem) const
{
	AccumulateVisitor am;

	elem.Accept(am);

	return am.GetDuration();
}