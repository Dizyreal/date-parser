import json
import random
from datetime import datetime, timedelta
import calendar

def generate_random_date(start_year=1900, end_year=2030):
    """Генерирует случайную дату"""
    year = random.randint(start_year, end_year)
    month = random.randint(1, 12)
    
    # Получаем максимальный день в месяце
    max_day = calendar.monthrange(year, month)[1]
    day = random.randint(1, max_day)
    
    return datetime(year, month, day)

def format_date_numeric(date, format_type):
    """Форматирует дату в числовом формате"""
    day = date.day
    month = date.month
    year = date.year
    
    if format_type == "dd.mm.yyyy":
        return f"{day:02d}.{month:02d}.{year}"
    elif format_type == "dd.mm.yy":
        return f"{day:02d}.{month:02d}.{year % 100:02d}"
    elif format_type == "mm/dd/yyyy":
        return f"{month:02d}/{day:02d}/{year}"
    elif format_type == "yyyy-mm-dd":
        return f"{year}-{month:02d}-{day:02d}"
    elif format_type == "dd/mm/yyyy":
        return f"{day:02d}/{month:02d}/{year}"
    elif format_type == "dd-mm-yyyy":
        return f"{day:02d}-{month:02d}-{year}"
    else:
        return f"{day}.{month}.{year}"

def format_date_text_russian(date, short=False):
    """Форматирует дату на русском языке"""
    months_full = {
        1: "января", 2: "февраля", 3: "марта", 4: "апреля",
        5: "мая", 6: "июня", 7: "июля", 8: "августа",
        9: "сентября", 10: "октября", 11: "ноября", 12: "декабря"
    }
    months_short = {
        1: "янв", 2: "фев", 3: "мар", 4: "апр", 5: "мая",
        6: "июн", 7: "июл", 8: "авг", 9: "сен", 10: "окт",
        11: "ноя", 12: "дек"
    }
    
    month = months_short[date.month] if short else months_full[date.month]
    return f"{date.day} {month} {date.year}"

def format_date_text_english(date, short=False):
    """Форматирует дату на английском языке"""
    months_full = {
        1: "january", 2: "february", 3: "march", 4: "april",
        5: "may", 6: "june", 7: "july", 8: "august",
        9: "september", 10: "october", 11: "november", 12: "december"
    }
    months_short = {
        1: "jan", 2: "feb", 3: "mar", 4: "apr", 5: "may",
        6: "jun", 7: "jul", 8: "aug", 9: "sep", 10: "oct",
        11: "nov", 12: "dec"
    }
    
    month = months_short[date.month] if short else months_full[date.month]
    return f"{date.day} {month} {date.year}"

def add_noise(date_str):
    """Добавляет случайные буквы в дату для теста очистки"""
    if random.random() < 0.1:  # 10% дат с мусором
        pos = random.randint(1, len(date_str) - 1)
        noise_char = random.choice("abcdefghijklmnopqrstuvwxyzпров")
        return date_str[:pos] + noise_char + date_str[pos:]
    return date_str

def generate_dates_dataset(count=100000):
    """Генерирует набор случайных дат"""
    formats = [
        "dd.mm.yyyy",
        "dd.mm.yy",
        "mm/dd/yyyy",
        "yyyy-mm-dd",
        "dd/mm/yyyy",
        "dd-mm-yyyy"
    ]
    
    text_types = [
        ("russian_full", "ru_full"),
        ("russian_short", "ru_short"),
        ("english_full", "en_full"),
        ("english_short", "en_short")
    ]
    
    dates = []
    
    for _ in range(count):
        # 70% числовые форматы, 30% текстовые
        if random.random() < 0.7:
            # Числовой формат
            format_type = random.choice(formats)
            date = generate_random_date()
            raw_date = format_date_numeric(date, format_type)
            
            # Добавляем немного невалидных дат (около 3%)
            if random.random() < 0.03:
                # Делаем невалидную дату
                if random.choice([True, False]):
                    # Неправильный день
                    raw_date = raw_date.replace(f"{date.day:02d}", f"{random.randint(32, 99):02d}")
                else:
                    # Неправильный месяц
                    month_part = f"{date.month:02d}"
                    if "/" in raw_date:
                        raw_date = raw_date.replace(month_part, f"{random.randint(13, 99):02d}")
                    else:
                        raw_date = raw_date.replace(f".{month_part}.", f".{random.randint(13, 99):02d}.")
            
            # Добавляем шум
            raw_date = add_noise(raw_date)
            
        else:
            # Текстовый формат
            text_type, _ = random.choice(text_types)
            date = generate_random_date(1900, 2030)
            
            if text_type == "russian_full":
                raw_date = format_date_text_russian(date, short=False)
            elif text_type == "russian_short":
                raw_date = format_date_text_russian(date, short=True)
            elif text_type == "english_full":
                raw_date = format_date_text_english(date, short=False)
            else:
                raw_date = format_date_text_english(date, short=True)
            
            # Добавляем немного невалидных текстовых дат
            if random.random() < 0.03:
                raw_date = raw_date.replace(str(date.day), str(random.randint(32, 99)))
        
        dates.append({"raw_date": raw_date})
    
    return dates

def main():
    print("Генерация 100000 дат...")
    dates = generate_dates_dataset(100000)
    
    # Сохраняем в JSON файл
    output_file = "large_dates_dataset.json"
    with open(output_file, "w", encoding="utf-8") as f:
        json.dump(dates, f, ensure_ascii=False, indent=4)
    
    print(f"✅ Сгенерировано {len(dates)} дат")
    print(f"📁 Файл сохранён: {output_file}")
    
    # Показываем примеры
    print("\n📋 Примеры сгенерированных дат:")
    for i in range(min(20, len(dates))):
        print(f"  {i+1}. {dates[i]['raw_date']}")
    
    # Статистика
    numeric_count = 0
    text_count = 0
    for item in dates[:1000]:  # Считаем на первых 1000 для примера
        if any(c.isalpha() for c in item['raw_date']):
            text_count += 1
        else:
            numeric_count += 1
    
    print(f"\n📊 Статистика (на первых 1000 записях):")
    print(f"  Числовые даты: {numeric_count} ({numeric_count/10:.1f}%)")
    print(f"  Текстовые даты: {text_count} ({text_count/10:.1f}%)")

if __name__ == "__main__":
    main()