#include "DurationVisitor.h"

void DurationVisitor::Visit(Song const& song)
{
	mDuration += song.GetDuration();
}

void DurationVisitor::Visit(Album const& album)
{
}

void DurationVisitor::Visit(Collection const& collection)
{	
}

size_t DurationVisitor::GetDuration() const
{
	return mDuration;
}
