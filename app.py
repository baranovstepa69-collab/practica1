from flask import Flask, jsonify, request, render_template_string
import pymysql
from pymysql import Error
import json

app = Flask(__name__)

# Настройки подключения к MySQL
DB_CONFIG = {
    'host': 'localhost',
    'user': 'WebAppUser',
    'password': 'StrongP@ssw0rd',
    'database': 'BookCatalogDB',
    'charset': 'utf8mb4',
    'cursorclass': pymysql.cursors.DictCursor
}

def get_db_connection():
    """Создание подключения к базе данных"""
    try:
        connection = pymysql.connect(**DB_CONFIG)
        return connection
    except Error as e:
        print(f"Ошибка подключения к БД: {e}")
        return None

@app.route('/')
def index():
    """Главная страница"""
    html = '''
    <!DOCTYPE html>
    <html>
    <head>
        <title>Книжный каталог</title>
        <meta charset="utf-8">
        <style>
            body { font-family: Arial, sans-serif; margin: 40px; }
            h1 { color: #333; }
            .books { display: flex; flex-wrap: wrap; gap: 20px; margin-top: 20px; }
            .book-card {
                border: 1px solid #ddd;
                border-radius: 8px;
                padding: 15px;
                width: 250px;
                box-shadow: 0 2px 4px rgba(0,0,0,0.1);
            }
            .book-title { font-size: 1.2em; font-weight: bold; color: #2c3e50; }
            .book-author { color: #7f8c8d; margin: 5px 0; }
            .book-year { color: #95a5a6; font-size: 0.9em; }
            .book-price { color: #27ae60; font-weight: bold; margin-top: 10px; }
            .available { color: green; }
            .unavailable { color: red; }
            .api-link { margin-top: 30px; padding: 10px; background: #ecf0f1; border-radius: 5px; }
            a { text-decoration: none; color: #3498db; }
        </style>
    </head>
    <body>
        <h1>Книжный каталог</h1>
        
        <div class="api-link">
            <strong>API Endpoint:</strong> 
            <a href="/api/books">/api/books</a> - Получить список книг в формате JSON
        </div>
        
        <div class="books" id="books">
            Загрузка книг...
        </div>
        
        <script>
            fetch('/api/books')
                .then(response => response.json())
                .then(books => {
                    const container = document.getElementById('books');
                    container.innerHTML = books.map(book => `
                        <div class="book-card">
                            <div class="book-title">${book.Title}</div>
                            <div class="book-author">${book.Author}</div>
                            <div class="book-year">${book.Year} год</div>
                            <div class="book-price">${book.Price} руб.</div>
                            <div class="${book.IsAvailable ? 'available' : 'unavailable'}">
                                ${book.IsAvailable ? 'В наличии' : 'Нет в наличии'}
                            </div>
                        </div>
                    `).join('');
                })
                .catch(error => {
                    document.getElementById('books').innerHTML = '<p>Ошибка загрузки данных</p>';
                    console.error('Error:', error);
                });
        </script>
    </body>
    </html>
    '''
    return render_template_string(html)

@app.route('/api/books')
def get_books():
    """API: Получение списка всех книг в формате JSON"""
    connection = get_db_connection()
    if not connection:
        return jsonify({'error': 'Ошибка подключения к базе данных'}), 500
    
    try:
        with connection.cursor() as cursor:
            cursor.execute("""
                SELECT ID, Title, Author, Year, Price, IsAvailable 
                FROM Books 
                ORDER BY ID
            """)
            books = cursor.fetchall()
            
            for book in books:
                book['IsAvailable'] = bool(book['IsAvailable'])
                book['Price'] = float(book['Price'])
            
            return jsonify(books)
    except Error as e:
        return jsonify({'error': str(e)}), 500
    finally:
        connection.close()

@app.route('/api/books/<int:book_id>')
def get_book(book_id):
    """API: Получение информации о конкретной книге"""
    connection = get_db_connection()
    if not connection:
        return jsonify({'error': 'Ошибка подключения к базе данных'}), 500
    
    try:
        with connection.cursor() as cursor:
            cursor.execute("""
                SELECT ID, Title, Author, Year, Price, IsAvailable 
                FROM Books 
                WHERE ID = %s
            """, (book_id,))
            book = cursor.fetchone()
            
            if book:
                book['IsAvailable'] = bool(book['IsAvailable'])
                book['Price'] = float(book['Price'])
                return jsonify(book)
            else:
                return jsonify({'error': 'Книга не найдена'}), 404
    except Error as e:
        return jsonify({'error': str(e)}), 500
    finally:
        connection.close()

@app.route('/api/books/add', methods=['POST'])
def add_book():
    """API: Добавление новой книги (пример)"""
    if not request.is_json:
        return jsonify({'error': 'Требуется JSON'}), 400
    
    data = request.get_json()
    required_fields = ['Title', 'Author', 'Year', 'Price']
    
    for field in required_fields:
        if field not in data:
            return jsonify({'error': f'Отсутствует поле: {field}'}), 400
    
    connection = get_db_connection()
    if not connection:
        return jsonify({'error': 'Ошибка подключения к базе данных'}), 500
    
    try:
        with connection.cursor() as cursor:
            sql = """
                INSERT INTO Books (Title, Author, Year, Price, IsAvailable)
                VALUES (%s, %s, %s, %s, %s)
            """
            cursor.execute(sql, (
                data['Title'],
                data['Author'],
                data['Year'],
                data['Price'],
                data.get('IsAvailable', True)
            ))
            connection.commit()
            
            return jsonify({
                'message': 'Книга успешно добавлена',
                'id': cursor.lastrowid
            }), 201
    except Error as e:
        return jsonify({'error': str(e)}), 500
    finally:
        connection.close()

if __name__ == '__main__':
    print("Запуск книжного каталога...")
    print("Главная страница: http://localhost:5000")
    print("API Endpoint: http://localhost:5000/api/books")
    app.run(host='0.0.0.0', port=5000, debug=True)