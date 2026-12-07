# HTTP-запрос и результат

Клиент выбирает метод и адрес ресурса, сервер возвращает статус, заголовки и при необходимости тело. HTTPS защищает обмен средствами TLS. Идемпотентность означает одинаковый ожидаемый эффект повторной операции на ресурс, даже если статус ответа изменится.

## Создание пользователя

```http
POST /api/users HTTP/1.1
Host: api.meer.test
Content-Type: application/json
Authorization: Bearer <учебный-токен>

{"name":"Alex","email":"alex@example.test"}
```

Метод POST просит сервер создать запись в коллекции /api/users. Content-Type задаёт формат, Authorization передаёт учётные данные запроса.

```http
HTTP/1.1 201 Created
Location: /api/users/42
Content-Type: application/json

{"id":42,"name":"Alex"}
```

Код 201 подтверждает создание. Location указывает, где доступен результат.

| Действие | Запрос | Тело |
|---|---|---|
| Прочитать каталог | GET /api/products | Пустое |
| Добавить товар | POST /api/products | {"name":"Mouse","price":1500} |
| Частично изменить цену | PATCH /api/products/7 | {"price":1400} |
| Удалить запись | DELETE /api/products/7 | Пустое |

PUT обычно передаёт полное новое представление известного ресурса. Повтор DELETE оставляет ресурс удалённым.
