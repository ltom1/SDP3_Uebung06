#include "Song.h"
#include "Album.h"

Song::Song(std::string const& name, size_t const duration, Album::WPtr album) :
	PlaylistElement{ name },
	mDuration{ duration }
{ }

void Song::Accept(IPlaylistVisitor & visitor) const
{
}

std::string_view Song::GetAlbumName() const
{
	return std::string_view();
}


std::string_view Song::GetArtist() const
{
	return std::string_view();
}


size_t Song::GetDuration() const
{
	return size_t();
}
