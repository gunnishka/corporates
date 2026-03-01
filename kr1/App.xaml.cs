using System.Windows;

namespace LibraryApp;




public partial class App : Application
{
    protected override void OnStartup(StartupEventArgs e)
    {
        base.OnStartup(e);

        
        DispatcherUnhandledException += (s, ex) =>
        {
            MessageBox.Show($"Неожиданная ошибка:\n{ex.Exception.Message}",
                "Ошибка", MessageBoxButton.OK, MessageBoxImage.Error);
            ex.Handled = true;
        };
    }
}
