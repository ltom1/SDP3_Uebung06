#include "Album.h"
#include "IPlaylistVisitor.h"
#include <stdexcept>

static auto constexpr cErrNullptr = "Provided Song was nullptr";

Album::Album(std::string const& name, std::string const& artist) :
	PlaylistElement{ name },
	mArtist{ artist }
{}

void Album::Accept(IPlaylistVisitor& visitor) const
{
	visitor.Visit(*this);
	for (auto const& elem : mSongs)
	{
		if (!elem) continue; // Should not happen.

		elem->Accept(visitor);
	}
	visitor.Leave(*this);
}

std::string_view Album::GetArtist() const
{
	return mArtist;
}

size_t Album::GetSongCount() const
{
	return mSongs.size();
}

void Album::Add(Song::SPtr song)
{
	if (!song) throw std::invalid_argument(cErrNullptr);

	mSongs.emplace_back(std::move(song));
}

