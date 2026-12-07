
# 2.1

# 2.2 Algorithm

This program is the Algorithm part of the authentication module. It takes each user's 3,000 keystroke samples, splits them into an enrollment set and 5 verification sets, and calculates a deviation score between them using the formula from the lab. It then finds the FAR, FRR, and EER across all 5 users.

### Features

- Splits each user's 3,000 samples into 6 sets of 500 (1 enrollment set, 5 verification sets).
- Calculates the deviation `D` between a reference set and a monitored set using the digraph (fly time) and monograph (dwell time) differences from the lab's formula.
- Guards against dividing by 0 when a sample's fly time or dwell time is 0.
- Sweeps a range of thresholds and reports the FAR and FRR at each one, along with the threshold closest to the EER.
- Also lets you type in your own threshold to test manually.

### Compile and Run

```bash
gcc algorithm.c authentication.c -o algorithm
./algorithm user1.txt user2.txt user3.txt user4.txt user5.txt
```

Pass in all 5 users' data files as arguments, in order. The program loads and splits all 5 users, prints the FAR/FRR sweep table, then prompts you for a threshold to test manually.

### Example Output

```text
all 5 users loaded and split into 6 sets of 500 samples each.

thr%    FAR     FRR
0       0.000   1.000
...
70      0.550   0.480
...

closest to EER at threshold = 70% -> FAR = 0.550, FRR = 0.480

enter a threshold to test (%): 70
at threshold 70.0% -> FAR = 0.550, FRR = 0.480
```

# 3.1 Access Control Lists Authorization Program
This program is the ACL part of the authorization module. It stores the access control matrix from the lab and checks whether a user has a given access (read, write, or execute) to a file. It can also edit the matrix.

### Features
- Stores the access control matrix from the lab (5 users, 6 files).
- Given a user, file, and access right, checks the matrix and returns whether it's granted or denied.
- A user not listed for a file gets the default public access `x` (execute).
- The matrix can be edited while the program runs.

### Compile and Run

```bash
gcc acl.c -o acl
./acl
```

It prints the ACL for every file, then shows a menu (1=check, 2=edit, 3=quit). To check, enter the user, file, and access right. To edit, enter the user, file, and new rights.
# 3.2 RBAC Authorization Program

## How to Compile and Run

Navigate to the src folder containing `rbac.c`, then compile and run via:

   ```bash
   gcc rbac.c -o rbac
   ./rbac
   ```

## How to Test

The program automatically assigns users to roles and displays the access control matrix.

When prompted:
- Enter `1` to check access permissions.
- Enter `2` to quit.

To test an access request, enter the user ID, file ID, and requested permission.

**Input format:**
```text
user_id file_id access_right
```

### Example Test Cases

| User ID | File ID | Requested Access | Expected Result |
|---|---|---|---|
| 1 (Sales) | 1 | `r` | Granted |
| 1 (Sales) | 2 | `w` | Denied |
| 3 (Technical) | 4 | `r` | Granted |
| 5 (Manager) | 1 | `rwx` | Granted |

### Example Output

```text
1=check  2=quit: 1
user file access: 1 1 r
Your 'r' access request to the file '1' is granted
```

## Access Permissions

- `r` = Read
- `w` = Write
- `x` = Execute
- `rwx` = All permissions

