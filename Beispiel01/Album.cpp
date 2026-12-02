#include "Album.h"

Album::Album(std::string const& name, std::string artist) :
	PlaylistElement{ name }
{
}

void Album::Accept(IPlaylistVisitor& visitor) const
{
}

std::string_view Album::GetArtist() const
{
	return std::string_view();
}

void Album::Add(Song::SPtr song)
{
}

