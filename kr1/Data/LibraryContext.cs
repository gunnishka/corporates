using System.IO;
using LibraryApp.Models;
using Microsoft.EntityFrameworkCore;

namespace LibraryApp.Data;
public class LibraryContext : DbContext
{
    
    public DbSet<Book> Books { get; set; }
    public DbSet<Author> Authors { get; set; }
    public DbSet<Genre> Genres { get; set; }

    protected override void OnConfiguring(DbContextOptionsBuilder optionsBuilder)
    {
        
        var dbPath = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "library.db");
        optionsBuilder.UseSqlite($"Data Source={dbPath}");
    }
    protected override void OnModelCreating(ModelBuilder modelBuilder)
    {
        modelBuilder.Entity<Author>(entity =>
        {
            entity.HasKey(a => a.Id);

            entity.Property(a => a.FirstName)
                  .IsRequired()
                  .HasMaxLength(100);

            entity.Property(a => a.LastName)
                  .IsRequired()
                  .HasMaxLength(100);

            entity.Property(a => a.Country)
                  .HasMaxLength(100);

            entity.HasIndex(a => new { a.FirstName, a.LastName });
        });

        modelBuilder.Entity<Genre>(entity =>
        {
            entity.HasKey(g => g.Id);

            entity.Property(g => g.Name)
                  .IsRequired()
                  .HasMaxLength(100);

            entity.Property(g => g.Description)
                  .HasMaxLength(500);

            entity.HasIndex(g => g.Name).IsUnique();
        });

        modelBuilder.Entity<Book>(entity =>
        {
            entity.HasKey(b => b.Id);

            entity.Property(b => b.Title)
                  .IsRequired()
                  .HasMaxLength(300);

            entity.Property(b => b.ISBN)
                  .IsRequired()
                  .HasMaxLength(20);

            entity.Property(b => b.PublishYear)
                  .IsRequired();

            entity.Property(b => b.QuantityInStock)
                  .IsRequired()
                  .HasDefaultValue(0);

            entity.HasIndex(b => b.ISBN).IsUnique();

            entity.HasOne(b => b.Author)
                  .WithMany(a => a.Books)
                  .HasForeignKey(b => b.AuthorId)
                  .OnDelete(DeleteBehavior.Cascade);

            entity.HasOne(b => b.Genre)
                  .WithMany(g => g.Books)
                  .HasForeignKey(b => b.GenreId)
                  .OnDelete(DeleteBehavior.Cascade);
        });

        modelBuilder.Entity<Author>().HasData(
            new Author { Id = 1, FirstName = "Лев", LastName = "Толстой", BirthDate = new DateTime(1828, 9, 9), Country = "Россия" },
            new Author { Id = 2, FirstName = "Фёдор", LastName = "Достоевский", BirthDate = new DateTime(1821, 11, 11), Country = "Россия" },
            new Author { Id = 3, FirstName = "Александр", LastName = "Пушкин", BirthDate = new DateTime(1799, 6, 6), Country = "Россия" }
        );

        modelBuilder.Entity<Genre>().HasData(
            new Genre { Id = 1, Name = "Роман", Description = "Крупное прозаическое произведение" },
            new Genre { Id = 2, Name = "Поэзия", Description = "Стихотворные произведения" },
            new Genre { Id = 3, Name = "Детектив", Description = "Произведения с расследованием преступлений" }
        );

        modelBuilder.Entity<Book>().HasData(
            new Book { Id = 1, Title = "Война и мир", AuthorId = 1, GenreId = 1, PublishYear = 1869, ISBN = "978-5-17-090000-1", QuantityInStock = 5 },
            new Book { Id = 2, Title = "Анна Каренина", AuthorId = 1, GenreId = 1, PublishYear = 1878, ISBN = "978-5-17-090000-2", QuantityInStock = 3 },
            new Book { Id = 3, Title = "Преступление и наказание", AuthorId = 2, GenreId = 1, PublishYear = 1866, ISBN = "978-5-17-090000-3", QuantityInStock = 7 },
            new Book { Id = 4, Title = "Евгений Онегин", AuthorId = 3, GenreId = 2, PublishYear = 1833, ISBN = "978-5-17-090000-4", QuantityInStock = 4 }
        );
    }
}

