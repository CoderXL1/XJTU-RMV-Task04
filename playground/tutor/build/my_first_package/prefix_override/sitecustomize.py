import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/leoxia/Code/XJTU-RMV-Task04/install/my_first_package'
