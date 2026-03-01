using LibraryApp.Data;
using LibraryApp.Models;
using System.Windows;

namespace LibraryApp.Views;





public partial class GenresWindow : Window
{
    private readonly LibraryContext _context;

    public GenresWindow()
    {
        InitializeComponent();
        _context = new LibraryContext();
        LoadGenres();
        GenresGrid.SelectionChanged += GenresGrid_SelectionChanged;
    }

    private void LoadGenres()
    {
        GenresGrid.ItemsSource = _context.Genres.OrderBy(g => g.Name).ToList();
    }

    private void GenresGrid_SelectionChanged(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
    {
        if (GenresGrid.SelectedItem is Genre genre)
        {
            NameBox.Text = genre.Name;
            DescriptionBox.Text = genre.Description ?? "";
        }
    }

    private void AddButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";
        if (!ValidateForm(out string name)) return;

        var genre = new Genre
        {
            Name = name,
            Description = DescriptionBox.Text.Trim()
        };
        _context.Genres.Add(genre);
        try
        {
            _context.SaveChanges();
            LoadGenres();
            ClearForm();
        }
        catch
        {
            ErrorText.Text = "Жанр с таким названием уже существует.";
        }
    }

    private void SaveButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";
        if (GenresGrid.SelectedItem is not Genre selected)
        { ErrorText.Text = "Выберите жанр для редактирования."; return; }
        if (!ValidateForm(out string name)) return;

        var genre = _context.Genres.Find(selected.Id);
        if (genre == null) return;
        genre.Name = name;
        genre.Description = DescriptionBox.Text.Trim();
        _context.SaveChanges();
        LoadGenres();
    }

    private void DeleteButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";
        if (GenresGrid.SelectedItem is not Genre selected)
        { ErrorText.Text = "Выберите жанр для удаления."; return; }

        var result = MessageBox.Show(
            $"Удалить жанр «{selected.Name}»?\nВсе книги этого жанра тоже будут удалены!",
            "Подтверждение", MessageBoxButton.YesNo, MessageBoxImage.Warning);

        if (result == MessageBoxResult.Yes)
        {
            var genre = _context.Genres.Find(selected.Id);
            if (genre != null)
            {
                _context.Genres.Remove(genre);
                _context.SaveChanges();
                LoadGenres();
                ClearForm();
            }
        }
    }

    private bool ValidateForm(out string name)
    {
        name = NameBox.Text.Trim();
        if (string.IsNullOrEmpty(name))
        { ErrorText.Text = "Введите название жанра."; return false; }
        return true;
    }

    private void ClearForm()
    {
        NameBox.Clear();
        DescriptionBox.Clear();
        GenresGrid.SelectedItem = null;
    }

    protected override void OnClosed(EventArgs e)
    {
        _context.Dispose();
        base.OnClosed(e);
    }
}
