import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Читаем данные из файла
df = pd.read_csv('data.csv')

# Теоретические кривые
n = df['n']
sqrt_n = np.sqrt(n)
log2_n = np.log2(n)

plt.figure(figsize=(12, 10))

# 1) Построение
plt.subplot(2, 2, 1)
plt.plot(n, df['build_sqrt_sum'], 'o-', label='Sqrt (sum/min)')
plt.plot(n, df['build_seg_sum'], 's-', label='SegTree (sum)')
plt.plot(n, n, 'k--', label='O(n)')
plt.xlabel('n')
plt.ylabel('Операций построения')
plt.title('Построение')
plt.legend()
plt.grid(True)

# 2) Запрос (корневая)
plt.subplot(2, 2, 2)
plt.plot(n, df['query_sqrt_sum'], 'o-', label='Sqrt (sum)')
plt.plot(n, df['query_sqrt_min'], 's-', label='Sqrt (min)')
plt.plot(n, 3 * sqrt_n, 'k--', label='O(√n)')
plt.xlabel('n')
plt.ylabel('Операций на запрос')
plt.title('Запрос: корневая декомпозиция')
plt.legend()
plt.grid(True)

# 3) Запрос (дерево отрезков)
plt.subplot(2, 2, 3)
plt.plot(n, df['query_seg_sum'], 'd-', label='SegTree (sum)')
plt.plot(n, 2 * log2_n, 'k--', label='O(log n)')
plt.xlabel('n')
plt.ylabel('Операций на запрос')
plt.title('Запрос: дерево отрезков')
plt.legend()
plt.grid(True)

# 4) Обновление
plt.subplot(2, 2, 4)
plt.plot(n, df['update_sqrt_sum'], 'o-', label='Sqrt (sum)')
plt.plot(n, df['update_sqrt_min'], 's-', label='Sqrt (min)')
plt.plot(n, df['update_seg_sum'], 'd-', label='SegTree (sum)')
plt.plot(n, 2 * sqrt_n, 'k--', label='O(√n) (sqrt)')
plt.plot(n, 2 * log2_n, 'r--', label='O(log n) (seg)')
plt.xlabel('n')
plt.ylabel('Операций на обновление')
plt.title('Обновление в точке')
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.show()