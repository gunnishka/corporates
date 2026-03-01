using LibraryApp.Data;
using LibraryApp.Models;
using System.Windows;

namespace LibraryApp.Views;






public partial class AuthorsWindow : Window
{
    private readonly LibraryContext _context;

    public AuthorsWindow()
    {
        InitializeComponent();
        _context = new LibraryContext();
        LoadAuthors();

        
        AuthorsGrid.SelectionChanged += AuthorsGrid_SelectionChanged;
    }

    private void LoadAuthors()
    {
        
        AuthorsGrid.ItemsSource = _context.Authors.OrderBy(a => a.LastName).ToList();
    }

    
    
    
    private void AuthorsGrid_SelectionChanged(object sender, System.Windows.Controls.SelectionChangedEventArgs e)
    {
        if (AuthorsGrid.SelectedItem is Author author)
        {
            FirstNameBox.Text = author.FirstName;
            LastNameBox.Text = author.LastName;
            BirthDatePicker.SelectedDate = author.BirthDate;
            CountryBox.Text = author.Country ?? "";
        }
    }

    private void AddButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";
        if (!ValidateForm(out string firstName, out string lastName)) return;

        var author = new Author
        {
            FirstName = firstName,
            LastName = lastName,
            BirthDate = BirthDatePicker.SelectedDate,
            Country = CountryBox.Text.Trim()
        };

        _context.Authors.Add(author);
        _context.SaveChanges();
        LoadAuthors();
        ClearForm();
    }

    private void SaveButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";
        if (AuthorsGrid.SelectedItem is not Author selected)
        { ErrorText.Text = "Выберите автора для редактирования."; return; }

        if (!ValidateForm(out string firstName, out string lastName)) return;

        
        var author = _context.Authors.Find(selected.Id);
        if (author == null) return;

        author.FirstName = firstName;
        author.LastName = lastName;
        author.BirthDate = BirthDatePicker.SelectedDate;
        author.Country = CountryBox.Text.Trim();

        _context.SaveChanges();
        LoadAuthors();
    }

    private void DeleteButton_Click(object sender, RoutedEventArgs e)
    {
        ErrorText.Text = "";
        if (AuthorsGrid.SelectedItem is not Author selected)
        { ErrorText.Text = "Выберите автора для удаления."; return; }

        var result = MessageBox.Show(
            $"Удалить автора «{selected.FullName}»?\nВсе его книги тоже будут удалены!",
            "Подтверждение", MessageBoxButton.YesNo, MessageBoxImage.Warning);

        if (result == MessageBoxResult.Yes)
        {
            var author = _context.Authors.Find(selected.Id);
            if (author != null)
            {
                _context.Authors.Remove(author);
                _context.SaveChanges();
                LoadAuthors();
                ClearForm();
            }
        }
    }

    private bool ValidateForm(out string firstName, out string lastName)
    {
        firstName = FirstNameBox.Text.Trim();
        lastName = LastNameBox.Text.Trim();

        if (string.IsNullOrEmpty(firstName))
        { ErrorText.Text = "Введите имя автора."; return false; }
        if (string.IsNullOrEmpty(lastName))
        { ErrorText.Text = "Введите фамилию автора."; return false; }

        return true;
    }

    private void ClearForm()
    {
        FirstNameBox.Clear();
        LastNameBox.Clear();
        BirthDatePicker.SelectedDate = null;
        CountryBox.Clear();
        AuthorsGrid.SelectedItem = null;
    }

    protected override void OnClosed(EventArgs e)
    {
        _context.Dispose();
        base.OnClosed(e);
    }
}
