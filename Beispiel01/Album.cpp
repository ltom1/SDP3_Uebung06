#include "Album.h"
#include "IPlaylistVisitor.h"

Album::Album(std::string const& name, std::string const& artist) :
	PlaylistElement{ name },
	mArtist{ artist }
{}

void Album::Accept(IPlaylistVisitor& visitor) const
{
	visitor.Visit(std::make_shared<Album>(*this));
	for (auto elem : mSongs)
	{
		elem->Accept(visitor);
	}
}

std::string_view Album::GetArtist() const
{
	return mArtist;
}

void Album::Add(Song::SPtr song)
{
	mSongs.emplace_back(song);
}

