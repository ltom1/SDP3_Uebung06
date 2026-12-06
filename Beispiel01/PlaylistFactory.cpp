#include "PlaylistFactory.h"

Album::SPtr PlaylistFactory::CreateAlbum(std::string const& name, std::string const& artist) const
{
	return std::make_shared<Album>(name, artist);
}

Collection::SPtr PlaylistFactory::CreateCollection(std::string const& name) const
{
	return std::make_shared<Collection>(name);
}

Song::SPtr PlaylistFactory::CreateSong(std::string const& name, size_t const duration, Album::WPtr album) const
{
	return Song::Construct(name, duration, std::move(album));
}