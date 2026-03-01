using LibraryApp.Data;
using LibraryApp.Models;
using Microsoft.EntityFrameworkCore;
using System.Windows;

namespace LibraryApp.Views;







public partial class BookEditWindow : Window
{
    private readonly LibraryContext _context;
    private readonly Book _book;
    private readonly bool _isNew;

    public BookEditWindow(Book? book = null)
    {
        InitializeComponent();
        _context = new LibraryContext();

        
        if (book == null)
        {
            _book = new Book();
            _isNew = true;
            Title = "Добавить книгу";
        }
        else
        {
            
            _book = _context.Books
                .Include(b => b.Author)
                .Include(b => b.Genre)
                .First(b => b.Id == book.Id);
            _isNew = false;
            Title = "Редактировать книгу";
        }

        LoadComboBoxes();
        FillFields();
    }

    
    
    
    private void LoadComboBoxes()
    {
        var authors = _context.Authors.OrderBy(a => a.LastName).ToList();
        var genres = _context.Genres.OrderBy(g => g.Name).ToList();

        AuthorCombo.ItemsSource = authors;
        GenreCombo.ItemsSource = genres;
    }

    
    
    
    private void FillFields()
    {
        TitleBox.Text = _book.Title;
        YearBox.Text = _book.PublishYear > 0 ? _book.PublishYear.ToString() : "";
        IsbnBox.Text = _book.ISBN;
        QtyBox.Text = _book.QuantityInStock.ToString();

        
        AuthorCombo.SelectedItem = (AuthorCombo.ItemsSource as List<Author>)
            ?.FirstOrDefault(a => a.Id == _book.AuthorId);
        GenreCombo.SelectedItem = (GenreCombo.ItemsSource as List<Genre>)
            ?.FirstOrDefault(g => g.Id == _book.GenreId);
    }

    private void SaveButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";

        
        if (string.IsNullOrWhiteSpace(TitleBox.Text))
        { ErrorText.Text = "Укажите название книги."; return; }

        if (AuthorCombo.SelectedItem is not Author selectedAuthor)
        { ErrorText.Text = "Выберите автора."; return; }

        if (GenreCombo.SelectedItem is not Genre selectedGenre)
        { ErrorText.Text = "Выберите жанр."; return; }

        if (!int.TryParse(YearBox.Text, out int year) || year < 1 || year > DateTime.Now.Year)
        { ErrorText.Text = "Введите корректный год издания."; return; }

        if (string.IsNullOrWhiteSpace(IsbnBox.Text))
        { ErrorText.Text = "Введите ISBN."; return; }

        if (!int.TryParse(QtyBox.Text, out int qty) || qty < 0)
        { ErrorText.Text = "Количество должно быть числом ≥ 0."; return; }

        
        _book.Title = TitleBox.Text.Trim();
        _book.AuthorId = selectedAuthor.Id;
        _book.GenreId = selectedGenre.Id;
        _book.PublishYear = year;
        _book.ISBN = IsbnBox.Text.Trim();
        _book.QuantityInStock = qty;

        try
        {
            if (_isNew)
                _context.Books.Add(_book);
            
            _context.SaveChanges();
            DialogResult = true;
        }
        catch (Exception ex)
        {
            ErrorText.Text = $"Ошибка сохранения: {ex.InnerException?.Message ?? ex.Message}";
        }
    }

    private void CancelButton_Click(object sender, RoutedEventArgs e)
    {
        DialogResult = false;
    }

    protected override void OnClosed(EventArgs e)
    {
        _context.Dispose();
        base.OnClosed(e);
    }
}
