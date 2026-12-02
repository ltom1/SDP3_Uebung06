#include "DurationVisitor.h"

void DurationVisitor::Visit(Song::SPtr song)
{
	mDuration += song->GetDuration();
}

void DurationVisitor::Visit(Album::SPtr album)
{
}

void DurationVisitor::Visit(Collection::SPtr collection)
{	
}

size_t DurationVisitor::GetDuration()
{
	return mDuration;
}
