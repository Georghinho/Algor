import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np

# Настройка стиля графиков
plt.style.use('seaborn-v0_8')
sns.set_palette("husl")


def plot_experiment_4_1():
    """График для эксперимента 4.1: Y=(ab)^k и X=(ab)^(1000*k)"""
    df = pd.read_csv('experiment4_1.csv')

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

    # Линейный масштаб
    ax1.plot(df['k'], df['T1'], label='Наивный алгоритм', linewidth=2)
    ax1.plot(df['k'], df['T2'], label='KMP', linewidth=2)
    ax1.set_xlabel('k')
    ax1.set_ylabel('Время (секунды)')
    ax1.set_title('Эксперимент 4.1: Линейный масштаб')
    ax1.legend()
    ax1.grid(True, alpha=0.3)

    # Логарифмический масштаб
    ax2.semilogy(df['k'], df['T1'], label='Наивный алгоритм', linewidth=2)
    ax2.semilogy(df['k'], df['T2'], label='KMP', linewidth=2)
    ax2.set_xlabel('k')
    ax2.set_ylabel('Время (секунды, log scale)')
    ax2.set_title('Эксперимент 4.1: Логарифмический масштаб')
    ax2.legend()
    ax2.grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig('experiment4_1.png', dpi=300, bbox_inches='tight')
    plt.show()

    # Вывод статистики
    print("Эксперимент 4.1 - Статистика:")
    print(f"Максимальное время наивного алгоритма: {df['T1'].max():.6f} сек")
    print(f"Максимальное время KMP: {df['T2'].max():.6f} сек")
    print(f"Отношение производительности: {df['T1'].max() / df['T2'].max():.2f}x")


def plot_experiment_4_2():
    """График для эксперимента 4.2: Y=(a)^m, X - случайная строка"""
    df = pd.read_csv('experiment4_2.csv')

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

    # Линейный масштаб
    ax1.plot(df['m'], df['T1'], label='Наивный алгоритм', linewidth=2)
    ax1.plot(df['m'], df['T2'], label='KMP', linewidth=2)
    ax1.set_xlabel('m (длина шаблона)')
    ax1.set_ylabel('Время (секунды)')
    ax1.set_title('Эксперимент 4.2: Линейный масштаб')
    ax1.legend()
    ax1.grid(True, alpha=0.3)

    # Логарифмический масштаб
    ax2.loglog(df['m'], df['T1'], label='Наивный алгоритм', linewidth=2)
    ax2.loglog(df['m'], df['T2'], label='KMP', linewidth=2)
    ax2.set_xlabel('m (длина шаблона)')
    ax2.set_ylabel('Время (секунды, log scale)')
    ax2.set_title('Эксперимент 4.2: Логарифмический масштаб')
    ax2.legend()
    ax2.grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig('experiment4_2.png', dpi=300, bbox_inches='tight')
    plt.show()

    # Вывод статистики
    print("\nЭксперимент 4.2 - Статистика:")
    print(f"Максимальное время наивного алгоритма: {df['T1'].max():.6f} сек")
    print(f"Максимальное время KMP: {df['T2'].max():.6f} сек")
    if df['T2'].max() > 0:
        print(f"Отношение производительности: {df['T1'].max() / df['T2'].max():.2f}x")


def plot_experiment_4_3():
    """График для эксперимента 4.3: Y=aaaaa, X=(aaaaab)^h"""
    df = pd.read_csv('experiment4_3.csv')

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6))

    # Линейный масштаб
    ax1.plot(df['h'], df['T1'], label='Наивный алгоритм', linewidth=2)
    ax1.plot(df['h'], df['T2'], label='KMP', linewidth=2)
    ax1.set_xlabel('h (количество повторений)')
    ax1.set_ylabel('Время (секунды)')
    ax1.set_title('Эксперимент 4.3: Линейный масштаб')
    ax1.legend()
    ax1.grid(True, alpha=0.3)

    # Логарифмический масштаб
    ax2.semilogy(df['h'], df['T1'], label='Наивный алгоритм', linewidth=2)
    ax2.semilogy(df['h'], df['T2'], label='KMP', linewidth=2)
    ax2.set_xlabel('h (количество повторений)')
    ax2.set_ylabel('Время (секунды, log scale)')
    ax2.set_title('Эксперимент 4.3: Логарифмический масштаб')
    ax2.legend()
    ax2.grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig('experiment4_3.png', dpi=300, bbox_inches='tight')
    plt.show()

    # Вывод статистики
    print("\nЭксперимент 4.3 - Статистика:")
    print(f"Максимальное время наивного алгоритма: {df['T1'].max():.6f} сек")
    print(f"Максимальное время KMP: {df['T2'].max():.6f} сек")
    print(f"Отношение производительности: {df['T1'].max() / df['T2'].max():.2f}x")


def plot_comparison():
    """Сравнительный график всех экспериментов"""
    fig, axes = plt.subplots(2, 3, figsize=(18, 12))

    # Загрузка данных
    df1 = pd.read_csv('experiment4_1.csv')
    df2 = pd.read_csv('experiment4_2.csv')
    df3 = pd.read_csv('experiment4_3.csv')

    # Эксперимент 4.1
    axes[0, 0].plot(df1['k'], df1['T1'], label='Наивный', linewidth=2)
    axes[0, 0].plot(df1['k'], df1['T2'], label='KMP', linewidth=2)
    axes[0, 0].set_xlabel('k')
    axes[0, 0].set_ylabel('Время (секунды)')
    axes[0, 0].set_title('Эксперимент 4.1\nY=(ab)^k, X=(ab)^(1000k)')
    axes[0, 0].legend()
    axes[0, 0].grid(True, alpha=0.3)

    axes[1, 0].semilogy(df1['k'], df1['T1'], label='Наивный', linewidth=2)
    axes[1, 0].semilogy(df1['k'], df1['T2'], label='KMP', linewidth=2)
    axes[1, 0].set_xlabel('k')
    axes[1, 0].set_ylabel('Время (log scale)')
    axes[1, 0].set_title('Эксперимент 4.1 (log scale)')
    axes[1, 0].legend()
    axes[1, 0].grid(True, alpha=0.3)

    # Эксперимент 4.2
    axes[0, 1].plot(df2['m'], df2['T1'], label='Наивный', linewidth=2)
    axes[0, 1].plot(df2['m'], df2['T2'], label='KMP', linewidth=2)
    axes[0, 1].set_xlabel('m')
    axes[0, 1].set_ylabel('Время (секунды)')
    axes[0, 1].set_title('Эксперимент 4.2\nY=a^m, X=случайная')
    axes[0, 1].legend()
    axes[0, 1].grid(True, alpha=0.3)

    axes[1, 1].semilogy(df2['m'], df2['T1'], label='Наивный', linewidth=2)
    axes[1, 1].semilogy(df2['m'], df2['T2'], label='KMP', linewidth=2)
    axes[1, 1].set_xlabel('m')
    axes[1, 1].set_ylabel('Время (log scale)')
    axes[1, 1].set_title('Эксперимент 4.2 (log scale)')
    axes[1, 1].legend()
    axes[1, 1].grid(True, alpha=0.3)

    # Эксперимент 4.3
    axes[0, 2].plot(df3['h'], df3['T1'], label='Наивный', linewidth=2)
    axes[0, 2].plot(df3['h'], df3['T2'], label='KMP', linewidth=2)
    axes[0, 2].set_xlabel('h')
    axes[0, 2].set_ylabel('Время (секунды)')
    axes[0, 2].set_title('Эксперимент 4.3\nY=aaaaa, X=(aaaaab)^h')
    axes[0, 2].legend()
    axes[0, 2].grid(True, alpha=0.3)

    axes[1, 2].semilogy(df3['h'], df3['T1'], label='Наивный', linewidth=2)
    axes[1, 2].semilogy(df3['h'], df3['T2'], label='KMP', linewidth=2)
    axes[1, 2].set_xlabel('h')
    axes[1, 2].set_ylabel('Время (log scale)')
    axes[1, 2].set_title('Эксперимент 4.3 (log scale)')
    axes[1, 2].legend()
    axes[1, 2].grid(True, alpha=0.3)

    plt.tight_layout()
    plt.savefig('all_experiments_comparison.png', dpi=300, bbox_inches='tight')
    plt.show()


if __name__ == "__main__":
    print("Построение графиков для экспериментов...")

    # Построение отдельных графиков
    plot_experiment_4_1()
    plot_experiment_4_2()
    plot_experiment_4_3()

    # Построение сравнительного графика
    plot_comparison()

    print("\nВсе графики сохранены в файлы:")
    print("- experiment4_1.png")
    print("- experiment4_2.png")
    print("- experiment4_3.png")
    print("- all_experiments_comparison.png")