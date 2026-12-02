#ifndef IPLAYLISTVISITOR_H
#define IPLAYLISTVISITOR_H

#include "Album.h"
#include "Song.h"
#include "Collection.h"

class IPlaylistVisitor
{
public:
	
	virtual void Visit(Album::SPtr album) = 0;

	
	virtual void Visit(Song::SPtr song) = 0;
	
	
	virtual void Visit(Collection::SPtr song) = 0;



};

#endif