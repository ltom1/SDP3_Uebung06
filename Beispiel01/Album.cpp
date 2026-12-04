#include "Album.h"
#include "IPlaylistVisitor.h"

Album::Album(std::string const& name, std::string const& artist) :
	PlaylistElement{ name },
	mArtist{ artist }
{}

void Album::Accept(IPlaylistVisitor& visitor) const
{
	visitor.Visit(*this);
	for (auto elem : mSongs)
	{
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
	mSongs.emplace_back(song);
}

