using LibraryApp.Data;
using LibraryApp.Models;
using LibraryApp.Views;
using Microsoft.EntityFrameworkCore;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;

namespace LibraryApp;









public partial class MainWindow : Window
{
    private LibraryContext _context;

    public MainWindow()
    {
        InitializeComponent();

        _context = new LibraryContext();

        
        
        
        _context.Database.EnsureCreated();

        LoadFilters();
        LoadBooks();
    }

    
    
    
    
    private void LoadFilters()
    {
        
        var authors = new List<Author?> { null }; 
        authors.AddRange(_context.Authors.OrderBy(a => a.LastName).ToList());
        AuthorFilter.ItemsSource = authors;
        AuthorFilter.SelectedIndex = 0;

        
        var genres = new List<Genre?> { null }; 
        genres.AddRange(_context.Genres.OrderBy(g => g.Name).ToList());
        GenreFilter.ItemsSource = genres;
        GenreFilter.SelectedIndex = 0;
    }

    
    
    
    
    
    private void LoadBooks()
    {
        
        var query = _context.Books
            .Include(b => b.Author)   
            .Include(b => b.Genre)    
            .AsQueryable();

        
        var searchText = SearchBox.Text.Trim();
        if (!string.IsNullOrEmpty(searchText))
        {
            query = query.Where(b =>
                b.Title.ToLower().Contains(searchText.ToLower()));
        }

        
        if (AuthorFilter.SelectedItem is Author selectedAuthor)
        {
            query = query.Where(b => b.AuthorId == selectedAuthor.Id);
        }

        
        if (GenreFilter.SelectedItem is Genre selectedGenre)
        {
            query = query.Where(b => b.GenreId == selectedGenre.Id);
        }

        
        var books = query.OrderBy(b => b.Title).ToList();
        BooksGrid.ItemsSource = books;

        
        UpdateStatus(books);
    }

    
    
    
    private void UpdateStatus(List<Book> books)
    {
        StatusText.Text = $"Книг найдено: {books.Count}";
        int zeroStock = books.Count(b => b.QuantityInStock == 0);
        ZeroStockText.Text = zeroStock > 0
            ? $"⚠ Нет в наличии: {zeroStock} (выделены красным)"
            : "✓ Все книги в наличии";
    }

    
    private void Filter_Changed(object sender, EventArgs e) => LoadBooks();

    private void ResetFilters_Click(object sender, RoutedEventArgs e)
    {
        SearchBox.Text = "";
        AuthorFilter.SelectedIndex = 0;
        GenreFilter.SelectedIndex = 0;
        LoadBooks();
    }

    

    
    
    
    
    private void AddBook_Click(object sender, RoutedEventArgs e)
    {
        
        _context.Dispose();
        _context = new LibraryContext();

        var window = new BookEditWindow(null) { Owner = this };
        if (window.ShowDialog() == true)
        {
            
            _context.Dispose();
            _context = new LibraryContext();
            LoadFilters();
            LoadBooks();
        }
    }

    
    
    
    private void EditBook_Click(object sender, RoutedEventArgs e)
    {
        if (BooksGrid.SelectedItem is not Book selected)
        {
            MessageBox.Show("Выберите книгу для редактирования.", "Внимание",
                MessageBoxButton.OK, MessageBoxImage.Information);
            return;
        }

        _context.Dispose();
        _context = new LibraryContext();

        var window = new BookEditWindow(selected) { Owner = this };
        if (window.ShowDialog() == true)
        {
            _context.Dispose();
            _context = new LibraryContext();
            LoadFilters();
            LoadBooks();
        }
    }

    
    
    
    private void DeleteBook_Click(object sender, RoutedEventArgs e)
    {
        if (BooksGrid.SelectedItem is not Book selected)
        {
            MessageBox.Show("Выберите книгу для удаления.", "Внимание",
                MessageBoxButton.OK, MessageBoxImage.Information);
            return;
        }

        var result = MessageBox.Show(
            $"Удалить книгу «{selected.Title}»?",
            "Подтверждение удаления",
            MessageBoxButton.YesNo, MessageBoxImage.Question);

        if (result == MessageBoxResult.Yes)
        {
            _context.Dispose();
            _context = new LibraryContext();
            var book = _context.Books.Find(selected.Id);
            if (book != null)
            {
                _context.Books.Remove(book);
                _context.SaveChanges();
                LoadBooks();
            }
        }
    }

    
    
    
    private void BooksGrid_DoubleClick(object sender, MouseButtonEventArgs e)
    {
        if (BooksGrid.SelectedItem is Book)
            EditBook_Click(sender, e);
    }

    

    private void OpenAuthors_Click(object sender, RoutedEventArgs e)
    {
        var window = new AuthorsWindow { Owner = this };
        window.ShowDialog();
        
        _context.Dispose();
        _context = new LibraryContext();
        LoadFilters();
        LoadBooks();
    }

    private void OpenGenres_Click(object sender, RoutedEventArgs e)
    {
        var window = new GenresWindow { Owner = this };
        window.ShowDialog();
        _context.Dispose();
        _context = new LibraryContext();
        LoadFilters();
        LoadBooks();
    }

    protected override void OnClosed(EventArgs e)
    {
        _context.Dispose();
        base.OnClosed(e);
    }
}
