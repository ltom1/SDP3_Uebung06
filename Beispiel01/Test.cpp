#include "gtest/gtest.h"

#include <vld.h>
#include "Song.h"
#include "PlaylistFactory.h"
#include "MusicPlayer.h"

#include "AccumulateVisitor.h"
#include "PrintVisitor.h"
#include "SearchVisitor.h"

using namespace std;

TEST(AccumulateVisitor, Test)
{
	Song::SPtr s1 = make_shared<Song>("Hells Bells", 312);
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");
	Collection::SPtr coll = make_shared<Collection>("Best of WaWi");

	AccumulateVisitor songVisitor;
	AccumulateVisitor albVisitor;
	AccumulateVisitor collVisitor;

	songVisitor.Visit(*s1);
	EXPECT_EQ(songVisitor.GetSongCount(), 1);
	EXPECT_EQ(songVisitor.GetDuration(), 312);


	albVisitor.Visit(*alb); // Does nothing
	albVisitor.Visit(*coll); // Does nothing

}

/////////////////////////////////////////////////////////////////////////////

TEST(Song, CTor) {
	Song const s("Hells Bells", 312);
	
	EXPECT_EQ(s.GetName(), "Hells Bells");
	EXPECT_EQ(s.GetDuration(), 312);

	EXPECT_EQ(s.GetArtist(), "unknown artist");
	EXPECT_EQ(s.GetAlbumName(), "unknown album");

	AccumulateVisitor visitor;

	s.Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 1);
	EXPECT_EQ(visitor.GetDuration(), 312);
	
}

TEST(Song, Construct)
{
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");
	Song::SPtr s = Song::Construct("Hells Bells", 312, alb);

	EXPECT_EQ(s->GetName(), "Hells Bells");
	EXPECT_EQ(s->GetDuration(), 312);

	EXPECT_EQ(s->GetArtist(), "AC/DC");
	EXPECT_EQ(s->GetAlbumName(), "Back In Black");

	AccumulateVisitor visitor;

	s->Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 1);
	EXPECT_EQ(visitor.GetDuration(), 312);

	try {
		Song::Construct("Song", 123, Album::WPtr{});
		FAIL();
	}
	catch (std::invalid_argument const& ex) {
		EXPECT_STREQ(ex.what(), "Album does not exist anymore.");
	}
}

/////////////////////////////////////////////////////////////////////////////

TEST(Album, Empty)
{
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");

	EXPECT_EQ(alb->GetName(), "Back In Black");
	EXPECT_EQ(alb->GetArtist(), "AC/DC");
	EXPECT_EQ(alb->GetSongCount(), 0);

	AccumulateVisitor visitor;

	alb->Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), 0);
	EXPECT_EQ(visitor.GetDuration(), 0);

}

TEST(Album, WithSongs)
{
	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");
	Song::SPtr s1 = Song::Construct("Hells Bells", 312, alb);
	Song::SPtr s2 = Song::Construct("Shoot To Thrill", 318, alb);
	Song::SPtr s3 = Song::Construct("What Do You Do for Money Honey", 215, alb);
	Song::SPtr s4 = Song::Construct("Givin the Dog a Bone", 212, alb);
	Song::SPtr s5 = Song::Construct("Let Me Put Yout Love Into You", 265, alb);
	Song::SPtr s6 = Song::Construct("Back In Black", 265, alb);

	EXPECT_EQ(alb->GetName(), "Back In Black");
	EXPECT_EQ(alb->GetArtist(), "AC/DC");
	EXPECT_EQ(alb->GetSongCount(), 6);

	AccumulateVisitor visitor;

	alb->Accept(visitor);

	EXPECT_EQ(visitor.GetSongCount(), alb->GetSongCount());
	EXPECT_EQ(visitor.GetDuration(), 1587);

}

/////////////////////////////////////////////////////////////////////////////

TEST(Collection, Nullptr)
{
	Collection c{ "Best of Peter" };
	try {
		c.Add(nullptr);
		FAIL();
	}
	catch (std::invalid_argument const& ex) {
		EXPECT_STREQ(ex.what(), "Provided PlaylistElement was nullptr");
	}
}

TEST(Collection, Empty)
{
	Collection::SPtr coll1 = make_shared<Collection>("Best of WaWi");

	EXPECT_EQ(coll1->GetName(), "Best of WaWi");

	AccumulateVisitor visitor1;
	AccumulateVisitor visitor2;
	AccumulateVisitor visitor3;
	AccumulateVisitor visitor4;

	coll1->Accept(visitor1);

	EXPECT_EQ(visitor1.GetSongCount(), 0);
	EXPECT_EQ(visitor1.GetDuration(), 0);


	Collection::SPtr coll2 = make_shared<Collection>("Bomboclat");

	coll1->Add(coll2); // Add another Collection to te Collection
	
	coll1->Accept(visitor2);

	EXPECT_EQ(visitor2.GetSongCount(), 0);
	EXPECT_EQ(visitor2.GetDuration(), 0);


	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC");

	coll1->Add(alb); // Add an empty Album to Collection
	coll1->Accept(visitor3);

	EXPECT_EQ(visitor3.GetSongCount(), 0);
	EXPECT_EQ(visitor3.GetDuration(), 0);

	Song::SPtr song = make_shared<Song>("pogeonplops", 84);

	coll1->Add(song); // Add a Song to Collection
	coll1->Accept(visitor4);

	EXPECT_EQ(visitor4.GetSongCount(), 1);
	EXPECT_EQ(visitor4.GetDuration(), 84);

}

TEST(Collection, WithElements)
{
	Collection::SPtr coll1 = make_shared<Collection>("Best of WaWi");

	EXPECT_EQ(coll1->GetName(), "Best of WaWi");

	Album::SPtr alb = make_shared<Album>("Back In Black", "AC/DC"); // Make Album with Songs
	Song::SPtr s1 = Song::Construct("Hells Bells", 312, alb);
	Song::SPtr s2 = Song::Construct("Shoot To Thrill", 318, alb);
	Song::SPtr s3 = Song::Construct("What Do You Do for Money Honey", 215, alb);
	Song::SPtr s4 = Song::Construct("Givin the Dog a Bone", 212, alb);
	Song::SPtr s5 = Song::Construct("Let Me Put Yout Love Into You", 265, alb);
	Song::SPtr s6 = Song::Construct("Back In Black", 265, alb);

	Song::SPtr song = make_shared<Song>("pogeonplops", 84); // Alone Song

	Collection::SPtr coll2 = make_shared<Collection>("Guade Scheibn"); // Subcollection with Songs
	coll2->Add(s1);
	coll2->Add(s6);


	coll1->Add(alb);
	coll1->Add(song);
	coll1->Add(coll2);
	coll1->Add(s2);

	AccumulateVisitor visitor;
	coll1->Accept(visitor);
	EXPECT_EQ(visitor.GetSongCount(), 6+1+2+1);
	EXPECT_EQ(visitor.GetDuration(), 1587+84+312+265+318);

}

/////////////////////////////////////////////////////////////////////////////

TEST(PlaylistFactory, Creation) {
	PlaylistFactory fact;

	Collection::SPtr const c = fact.CreateCollection("Collection");
	EXPECT_EQ(c->GetName(), "Collection");

	Album::SPtr const a = fact.CreateAlbum("Album", "Artist");
	EXPECT_EQ(a->GetName(), "Album");
	EXPECT_EQ(a->GetArtist(), "Artist");
	EXPECT_EQ(a->GetSongCount(), 0);

	Song::SPtr const s = fact.CreateSong("Song", 123, a);
	EXPECT_EQ(s->GetName(), "Song");
	EXPECT_EQ(s->GetArtist(), "Artist");
	EXPECT_EQ(s->GetAlbumName(), "Album");
	EXPECT_EQ(s->GetDuration(), 123);
	EXPECT_EQ(a->GetSongCount(), 1);
}

/////////////////////////////////////////////////////////////////////////////

TEST(PrintVisitor, One) {
	PlaylistFactory fact;
	ostringstream ost;
	PrintVisitor pv{ ost };

	Collection::SPtr const c = fact.CreateCollection("Collection");
	c->Accept(pv);
	EXPECT_EQ(ost.str(), "Collection: Collection (0 Songs) << 00:00\n");
	cout << ost.str();
	ost.str("");

	Album::SPtr const a = fact.CreateAlbum("Album", "Artist");
	a->Accept(pv);
	EXPECT_EQ(ost.str(), "Album: Album (0 Songs) << 00:00\n");
	cout << ost.str();
	ost.str("");

	Song const s1{ "Song1", 111 };
	s1.Accept(pv);
	EXPECT_EQ(ost.str(), "1. Song1 << 01:51 << unknown artist\n");
	cout << ost.str();
	ost.str("");

	Song::SPtr const s2 = fact.CreateSong("Song2", 222, a);
	s2->Accept(pv);
	EXPECT_EQ(ost.str(), "2. Song2 << 03:42 << Artist\n");
	cout << ost.str();
	ost.str("");
}

TEST(PrintVisitor, Complex) {
	PlaylistFactory fact;
	ostringstream ost;
	PrintVisitor pv{ ost };

	Collection::SPtr c1 = fact.CreateCollection("Collection1");
	Collection::SPtr c2 = fact.CreateCollection("Collection2");
	Collection::SPtr c3 = fact.CreateCollection("Collection3");
	Collection::SPtr const c4 = fact.CreateCollection("Collection4");

	Album::SPtr const a1 = fact.CreateAlbum("Album1", "Artist1");
	Album::SPtr const a2 = fact.CreateAlbum("Album2", "Artist2");
	Album::SPtr const a3 = fact.CreateAlbum("Album3", "Artist3");
	Album::SPtr const a4 = fact.CreateAlbum("Album4", "Artist4");

	Song::SPtr const s11 = fact.CreateSong("Song11", 11, a1);
	Song::SPtr const s12 = fact.CreateSong("Song12", 12, a1);
	Song::SPtr const s21 = fact.CreateSong("Song21", 21, a2);
	Song::SPtr const s22 = fact.CreateSong("Song22", 22, a2);
	Song::SPtr const s31 = fact.CreateSong("Song31", 31, a3);
	Song::SPtr const s32 = fact.CreateSong("Song32", 32, a3);
	Song::SPtr const s33 = fact.CreateSong("Song33", 33, a3);

	c3->Add(a2);
	c3->Add(a4);
	c3->Add(s31);

	c2->Add(a1);
	c2->Add(s22);
	c2->Add(c3);
	c2->Add(a3);
	c2->Add(c4);
	c2->Add(s22);

	c1->Add(s21);
	c1->Add(c2);
	c1->Add(a3);
	c1->Add(s11);

	c1->Accept(pv);
	EXPECT_EQ(ost.str(), "Collection: Collection1 (15 Songs) << 06:05\n  1. Song21 << 00:21 << Artist2\n  Collection: Collection2 (10 Songs) << 03:57\n    Album: Album1 (2 Songs) << 00:23\n      2. Song11 << 00:11 << Artist1\n      3. Song12 << 00:12 << Artist1\n    4. Song22 << 00:22 << Artist2\n    Collection: Collection3 (3 Songs) << 01:14\n      Album: Album2 (2 Songs) << 00:43\n        5. Song21 << 00:21 << Artist2\n        6. Song22 << 00:22 << Artist2\n      Album: Album4 (0 Songs) << 00:00\n      7. Song31 << 00:31 << Artist3\n    Album: Album3 (3 Songs) << 01:36\n      8. Song31 << 00:31 << Artist3\n      9. Song32 << 00:32 << Artist3\n     10. Song33 << 00:33 << Artist3\n    Collection: Collection4 (0 Songs) << 00:00\n   11. Song22 << 00:22 << Artist2\n  Album: Album3 (3 Songs) << 01:36\n   12. Song31 << 00:31 << Artist3\n   13. Song32 << 00:32 << Artist3\n   14. Song33 << 00:33 << Artist3\n 15. Song11 << 00:11 << Artist1\n");
	cout << ost.str();
	ost.str("");
}

TEST(PrintVisitor, Example) {
	PlaylistFactory fact;
	ostringstream ost;
	PrintVisitor pv{ ost };

	Album::SPtr const a1 = fact.CreateAlbum("All Along the Watchtower", "U2");
	Song::SPtr const s1 = fact.CreateSong("Pride", 202, a1);
	Song::SPtr const s2 = fact.CreateSong("Angel of Harlem", 192, a1);
	Song::SPtr const s3 = fact.CreateSong("All I want is you", 180, a1);

	Album::SPtr const a2 = fact.CreateAlbum("Best of 2010", "AC/DC");
	Song::SPtr const s4 = fact.CreateSong("Highway Hell", 245, a2);
	Song::SPtr const s5 = fact.CreateSong("Thunderstruck", 200, a2);
	Song::SPtr const s6 = fact.CreateSong("Runaway Train", 185, a2);

	Collection::SPtr c = fact.CreateCollection("My own Party Hits");
	c->Add(s1);
	c->Add(a2);

	a1->Accept(pv);
	a2->Accept(pv);
	c->Accept(pv);

	EXPECT_EQ(ost.str(), "Album: All Along the Watchtower (3 Songs) << 09:34\n  1. Pride << 03:22 << U2\n  2. Angel of Harlem << 03:12 << U2\n  3. All I want is you << 03:00 << U2\nAlbum: Best of 2010 (3 Songs) << 10:30\n  4. Highway Hell << 04:05 << AC/DC\n  5. Thunderstruck << 03:20 << AC/DC\n  6. Runaway Train << 03:05 << AC/DC\nCollection: My own Party Hits (4 Songs) << 13:52\n  7. Pride << 03:22 << U2\n  Album: Best of 2010 (3 Songs) << 10:30\n    8. Highway Hell << 04:05 << AC/DC\n    9. Thunderstruck << 03:20 << AC/DC\n   10. Runaway Train << 03:05 << AC/DC\n");
	cout << ost.str();
	ost.str("");
}

/////////////////////////////////////////////////////////////////////////////

TEST(SearchVisitor, EmptyStr) {
	try {
		SearchVisitor sv{ "" };
		FAIL();
	}
	catch (std::invalid_argument const& ex) {
		EXPECT_STREQ(ex.what(), "Invalid search pattern");
	}
}

TEST(SearchVisitor, Empty) {
	SearchVisitor sv{ "Test" };
	ostringstream ost;
	sv.Print(ost);
	EXPECT_EQ(ost.str(), "");
}

TEST(SearchVisitor, Example) {
	PlaylistFactory fact;
	ostringstream ost;
	SearchVisitor sv{ "ai" };

	Album::SPtr const a1 = fact.CreateAlbum("All Along the Watchtower", "U2");
	Song::SPtr const s1 = fact.CreateSong("Pride", 202, a1);
	Song::SPtr const s2 = fact.CreateSong("Angel of Harlem", 192, a1);
	Song::SPtr const s3 = fact.CreateSong("All I want is you", 180, a1);

	Album::SPtr const a2 = fact.CreateAlbum("Best of 2010", "AC/DC");
	Song::SPtr const s4 = fact.CreateSong("Highway to Hell", 245, a2);
	Song::SPtr const s5 = fact.CreateSong("Thunderstruck", 200, a2);
	Song::SPtr const s6 = fact.CreateSong("Runaway Train", 185, a2);

	Collection::SPtr c = fact.CreateCollection("My own Party Hits");
	c->Add(s1);
	c->Add(a2);

	a1->Accept(sv);
	a2->Accept(sv);
	c->Accept(sv);

	sv.Print(ost);
	EXPECT_EQ(ost.str(), "Runaway Train\n");
	cout << ost.str();
	ost.str("");

	SearchVisitor sv2{ "o" };
	a1->Accept(sv2);
	a2->Accept(sv2);
	c->Accept(sv2);

	sv2.Print(ost);
	EXPECT_EQ(ost.str(), "All Along the Watchtower\nAll I want is you\nAngel of Harlem\nBest of 2010\nHighway to Hell\nMy own Party Hits\n");
	cout << ost.str();
	ost.str("");
}

/////////////////////////////////////////////////////////////////////////////

TEST(MusicPlayer, Nullptr) {
	MusicPlayer mp;

	try {
		mp.Add(nullptr);
		FAIL();
	}
	catch (invalid_argument const& ex) {
		EXPECT_STREQ(ex.what(), "Provided PlaylistElement was nullptr");
	}
	
	try {
		mp.Remove(nullptr);
		FAIL();
	}
	catch (runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "PlaylistElement not found");
	}
}

TEST(MusicPlayer, Empty) {
	MusicPlayer mp;
	ostringstream ost;

	mp.Play(ost);
	EXPECT_EQ(ost.str(), "");
	ost.str("");

	EXPECT_EQ(mp.GetDuration(), 0);

	mp.Search("a", ost);
	EXPECT_EQ(ost.str(), "Search for \"a\": Found medias:\n");
	cout << ost.str();
	ost.str("");

	Collection::SPtr const c = PlaylistFactory{}.CreateCollection("Collection");
	EXPECT_EQ(mp.GetDuration(*c), 0);

	try {
		mp.Remove(c);
		FAIL();
	}
	catch (runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "PlaylistElement not found");
	}

	try {
		mp.Search("", ost);
		FAIL();
	}
	catch (invalid_argument const& ex) {
		EXPECT_STREQ(ex.what(), "Invalid search pattern");
	}

}

TEST(MusicPlayer, Example) {
	MusicPlayer mp;
	PlaylistFactory fact;
	ostringstream ost;

	Album::SPtr const a1 = fact.CreateAlbum("All Along the Watchtower", "U2");
	Song::SPtr const s1 = fact.CreateSong("Pride", 202, a1);
	Song::SPtr const s2 = fact.CreateSong("Angel of Harlem", 192, a1);
	Song::SPtr const s3 = fact.CreateSong("All I want is you", 180, a1);

	Album::SPtr const a2 = fact.CreateAlbum("Best of 2010", "AC/DC");
	Song::SPtr const s4 = fact.CreateSong("Highway to Hell", 245, a2);
	Song::SPtr const s5 = fact.CreateSong("Thunderstruck", 200, a2);
	Song::SPtr const s6 = fact.CreateSong("Runaway Train", 185, a2);

	Collection::SPtr c = fact.CreateCollection("My own Party Hits");
	c->Add(s1);
	c->Add(a2);

	mp.Add(a1);
	mp.Add(a2);
	mp.Add(c);

	mp.Play(ost);
	EXPECT_EQ(ost.str(), "Album: All Along the Watchtower (3 Songs) << 09:34\n  1. Pride << 03:22 << U2\n  2. Angel of Harlem << 03:12 << U2\n  3. All I want is you << 03:00 << U2\nAlbum: Best of 2010 (3 Songs) << 10:30\n  4. Highway to Hell << 04:05 << AC/DC\n  5. Thunderstruck << 03:20 << AC/DC\n  6. Runaway Train << 03:05 << AC/DC\nCollection: My own Party Hits (4 Songs) << 13:52\n  7. Pride << 03:22 << U2\n  Album: Best of 2010 (3 Songs) << 10:30\n    8. Highway to Hell << 04:05 << AC/DC\n    9. Thunderstruck << 03:20 << AC/DC\n   10. Runaway Train << 03:05 << AC/DC\n");
	cout << ost.str();
	ost.str("");

	mp.Search("ai", ost);
	EXPECT_EQ(ost.str(), "Search for \"ai\": Found medias:\nRunaway Train\n");
	cout << std::endl << ost.str();
	ost.str("");

	EXPECT_EQ(mp.GetDuration(), 2036);

	mp.Remove(a1);
	mp.Remove(a2);
	mp.Play(ost);
	EXPECT_EQ(ost.str(), "Collection: My own Party Hits (4 Songs) << 13:52\n  1. Pride << 03:22 << U2\n  Album: Best of 2010 (3 Songs) << 10:30\n    2. Highway to Hell << 04:05 << AC/DC\n    3. Thunderstruck << 03:20 << AC/DC\n    4. Runaway Train << 03:05 << AC/DC\n");
	cout << ost.str();
	ost.str("");
}