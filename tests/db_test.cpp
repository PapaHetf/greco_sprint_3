#include "book.hpp"
#include "book_database.hpp"
#include "filters.hpp"
#include <algorithm>
#include <comparators.hpp>
#include <gtest/gtest.h>
#include <initializer_list>
#include <statsistics.hpp>
#include <string>

using namespace bookdb;

TEST(TestBookDB, EmptyDB) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    auto res_genre_ratings = calculateGenreRatings(db.begin(), db.end());
    ASSERT_TRUE(res_genre_ratings.empty());

    auto avr_ratings = calculateAverageRating(db);
    ASSERT_EQ(avr_ratings, 0.0);

    auto random_books = sampleRandomBooks(db.begin(), db.end(), 5);
    ASSERT_TRUE(random_books.empty());

    auto top_ratings = getTopNBy(db, 5, comp::GreaterByRating{});
    ASSERT_TRUE(top_ratings.empty());

    auto filter_book =
        filterBooks(db.begin(), db.end(), all_of(YearBetween(1990, 2000), RatingAbove(4.5), GenreIs(Genre::Fiction)));

    ASSERT_TRUE(filter_book.empty());
}

TEST(TestBookDB, CheckEdgeParametrs) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.7, 328);

    auto top_books = getTopNBy(db, 10, comp::GreaterByRating{});
    ASSERT_EQ(top_books.begin()->get().author_, "George Orwell");

    auto random_books = sampleRandomBooks(db.begin(), db.end(), 10);
    ASSERT_EQ(random_books.begin()->get().title_, "1984");

    random_books = sampleRandomBooks(db.begin(), db.end(), 0);
    ASSERT_TRUE(random_books.empty());

    random_books = sampleRandomBooks(db.begin(), db.end(), -5);
    ASSERT_TRUE(random_books.empty());

    auto avr_ratings = calculateAverageRating(db);
    ASSERT_EQ(avr_ratings, 4.7);
}

TEST(TestBookDB, CheckConstructBookDataBase) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db = {
        {"And Then There Were None", "Agatha Christie", 1939, Genre::Mystery, 4.7, 272}};

    auto res = std::find(db.begin(), db.end(),
                         {"And Then There Were None", "Agatha Christie", 1939, Genre::Mystery, 4.7, 272});
    ASSERT_EQ(res->author_, "Agatha Christie");
}

TEST(TestBookDB, CheckEmplaceBackBookDataBase) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    db.EmplaceBack("A Game of Thrones", "George R.R. Martin", 1996, Genre::Fiction, 4.6, 694);

    ASSERT_EQ(db.GetBooks().back().author_, "George R.R. Martin");
};

TEST(TestBookDB, CheckPushBackBookDataBase) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    db.PushBack({"A Game of Thrones", "George R.R. Martin", 1996, Genre::Fiction, 4.6, 694});

    ASSERT_EQ(db.GetBooks().back().author_, "George R.R. Martin");

    {
        std::string author("Stieg Larsson");
        Book book_dragon_tattoo = {"The Girl with the Dragon Tattoo", author, 2005, Genre::Mystery, 4.4, 465};
        db.PushBack(book_dragon_tattoo);
    }

    ASSERT_EQ(db.GetBooks().back().author_, "Stieg Larsson");
};

TEST(TestBookDB, AverageRating) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.7, 328);
    db.EmplaceBack("Brave New World", "Aldous Huxley", 1932, Genre::SciFi, 4.5, 288);
    db.EmplaceBack("War and Peace", "Leo Tolstoy", 1869, Genre::Classic, 4.8, 1225);
    db.EmplaceBack("A Game of Thrones", "George R.R. Martin", 1996, Genre::Fiction, 4.6, 694);

    auto avrRating = calculateAverageRating(db);

    ASSERT_TRUE(abs(avrRating - 4.65) < 0.001);
}

TEST(TestBookDB, GenreRating) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.7, 328);
    db.EmplaceBack("Brave New World", "Aldous Huxley", 1932, Genre::SciFi, 4.5, 288);
    db.EmplaceBack("War and Peace", "Leo Tolstoy", 1869, Genre::Classic, 4.8, 1225);
    db.EmplaceBack("A Game of Thrones", "George R.R. Martin", 1996, Genre::Fiction, 4.6, 694);

    auto genreRating = calculateGenreRatings(db.begin(), db.end());

    ASSERT_TRUE(std::abs(genreRating[Genre::SciFi] - 4.6) < 0.001);

    ASSERT_TRUE(std::abs(genreRating[Genre::Fiction] - 4.6) < 0.001);
}

TEST(TestBookDB, TopNBy) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.7, 328);
    db.EmplaceBack("Brave New World", "Aldous Huxley", 1932, Genre::SciFi, 4.5, 288);
    db.EmplaceBack("War and Peace", "Leo Tolstoy", 1869, Genre::Classic, 4.8, 1225);
    db.EmplaceBack("A Game of Thrones", "George R.R. Martin", 1996, Genre::Fiction, 4.6, 694);

    auto topBooks = getTopNBy(db, 1, comp::GreaterByRating{});

    ASSERT_EQ(topBooks.begin()->get().author_, "Leo Tolstoy");
}

TEST(TestBookDB, CommonCheck) {
    bookdb::BookDatabase<std::vector<bookdb::Book>> db;

    // Классика антиутопии
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.7, 328);
    db.EmplaceBack("Brave New World", "Aldous Huxley", 1932, Genre::SciFi, 4.5, 288);

    // Русская классика
    db.EmplaceBack("War and Peace", "Leo Tolstoy", 1869, Genre::Classic, 4.8, 1225);
    db.EmplaceBack("Crime and Punishment", "Fyodor Dostoevsky", 1866, Genre::Classic, 4.6, 671);
    db.EmplaceBack("The Master and Margarita", "Mikhail Bulgakov", 1967, Genre::Mystery, 4.9, 384);

    // Фэнтези
    db.EmplaceBack("The Hobbit", "J.R.R. Tolkien", 1937, Genre::Fiction, 4.8, 310);
    db.EmplaceBack("The Lord of the Rings", "J.R.R. Tolkien", 1954, Genre::Fiction, 4.9, 1178);
    db.EmplaceBack("Harry Potter and the Philosopher's Stone", "J.K. Rowling", 1997, Genre::Fiction, 4.7, 320);

    // Научная фантастика
    db.EmplaceBack("Dune", "Frank Herbert", 1965, Genre::SciFi, 4.6, 412);
    db.EmplaceBack("Foundation", "Isaac Asimov", 1951, Genre::SciFi, 4.5, 255);
    db.EmplaceBack("Neuromancer", "William Gibson", 1984, Genre::SciFi, 4.3, 271);

    // Детективы
    db.EmplaceBack("And Then There Were None", "Agatha Christie", 1939, Genre::Mystery, 4.7, 272);
    db.EmplaceBack("The Girl with the Dragon Tattoo", "Stieg Larsson", 2005, Genre::Mystery, 4.4, 465);
    db.EmplaceBack("Gone Girl", "Gillian Flynn", 2012, Genre::Mystery, 4.2, 432);

    // Романы
    db.EmplaceBack("To Kill a Mockingbird", "Harper Lee", 1960, Genre::Novel, 4.8, 281);
    db.EmplaceBack("The Great Gatsby", "F. Scott Fitzgerald", 1925, Genre::Novel, 4.3, 180);
    db.EmplaceBack("One Hundred Years of Solitude", "Gabriel García Márquez", 1967, Genre::Novel, 4.6, 417);

    // Современная литература
    db.EmplaceBack("The Kite Runner", "Khaled Hosseini", 2003, Genre::Novel, 4.7, 371);
    db.EmplaceBack("The Da Vinci Code", "Dan Brown", 2003, Genre::Mystery, 3.9, 489);
    db.EmplaceBack("The Hunger Games", "Suzanne Collins", 2008, Genre::SciFi, 4.3, 374);

    // Дополнительные классические произведения
    db.EmplaceBack("Pride and Prejudice", "Jane Austen", 1813, Genre::Classic, 4.5, 432);
    db.EmplaceBack("Moby Dick", "Herman Melville", 1851, Genre::Classic, 4.1, 635);
    db.EmplaceBack("Don Quixote", "Miguel de Cervantes", 1605, Genre::Classic, 4.2, 1072);

    // Современное фэнтези
    db.EmplaceBack("A Game of Thrones", "George R.R. Martin", 1996, Genre::Fiction, 4.6, 694);
    db.EmplaceBack("The Name of the Wind", "Patrick Rothfuss", 2007, Genre::Fiction, 4.8, 662);

    // Научпоп и документальная литература
    db.EmplaceBack("Sapiens", "Yuval Noah Harari", 2011, Genre::NonFiction, 4.5, 443);
    db.EmplaceBack("Atomic Habits", "James Clear", 2018, Genre::NonFiction, 4.3, 320);

    auto filter_year = filterBooks(db.begin(), db.end(), all_of(YearBetween(1600, 1700)));

    ASSERT_EQ(filter_year.cbegin()->get().title_, "Don Quixote");

    auto filter_genre = filterBooks(db.begin(), db.end(), all_of(GenreIs(Genre::SciFi)));

    auto it = filter_genre.cbegin();
    ASSERT_EQ(it->get().title_, "1984");
    ++it;
    ASSERT_EQ(it->get().title_, "Brave New World");
    ++it;
    ASSERT_EQ(it->get().title_, "Dune");
    ++it;
    ASSERT_EQ(it->get().title_, "Foundation");
    ++it;
    ASSERT_EQ(it->get().title_, "Neuromancer");
    ++it;
    ASSERT_EQ(it->get().title_, "The Hunger Games");

    auto filter_book =
        filterBooks(db.begin(), db.end(), all_of(YearBetween(1990, 2000), RatingAbove(4.5), GenreIs(Genre::Fiction)));

    ASSERT_EQ(filter_book.cbegin()->get().title_, "Harry Potter and the Philosopher's Stone");
    ASSERT_EQ((filter_book.cbegin() + 1)->get().title_, "A Game of Thrones");

    std::sort(db.begin(), db.end(), comp::GreaterByRating{});

    ASSERT_EQ(db.begin()->title_, "The Master and Margarita");
    ASSERT_EQ((db.end() - 1)->title_, "The Da Vinci Code");

    auto res = getTopNBy(db, 2, comp::GreaterByRating{});

    ASSERT_EQ(res.begin()->get().title_, "The Lord of the Rings");
    ASSERT_EQ((res.begin() + 1)->get().title_, "The Master and Margarita");
}