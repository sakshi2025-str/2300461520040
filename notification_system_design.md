# Stage 1 - Notification System Design

## Objective

The goal is to create a Priority Inbox that displays the top 10 most important unread notifications. Priority is determined using a combination of notification type importance (weight) and recency (timestamp).

---

## Notification Structure

Each notification received from the API contains:

```json
{
  "ID": "notification_id",
  "Type": "Placement",
  "Message": "CSX Corporation hiring",
  "Timestamp": "2026-04-22 17:51:18"
}
```

---

## Priority Calculation

Each notification type is assigned a weight:

| Type | Weight |
|--------|--------|
| Placement | 10 |
| Result | 8 |
| Event | 5 |

The final priority score is calculated using:

Priority Score = (0.7 × Weight Score) + (0.3 × Recency Score)

Where:

- Weight Score represents the importance of the notification type.
- Recency Score is derived from the timestamp.
- More recent notifications receive higher scores.

This ensures that important notifications remain visible while still considering freshness.

---

## Data Structure Used

A Min Heap (Priority Queue) of fixed size 10 is used.

Reason:

- Efficiently maintains only the top 10 notifications.
- Avoids sorting the entire notification list whenever a new notification arrives.
- Supports continuous incoming notifications.

---

## Algorithm

1. Fetch notifications from the API.
2. Assign a weight based on notification type.
3. Calculate priority score.
4. Insert notification into a Min Heap.
5. If heap size exceeds 10:
   - Remove the notification with the lowest priority.
6. After processing all notifications, the heap contains the top 10 highest-priority notifications.
7. Display notifications in descending order of priority.

---

## Complexity Analysis

### Time Complexity

For N notifications:

- Heap insertion: O(log 10)
- Processing all notifications: O(N log 10)

Since log(10) is constant:

O(N)

### Space Complexity

Heap stores only 10 notifications:

O(10)

---

## Handling New Notifications

When a new notification arrives:

1. Calculate its priority score.
2. Compare it with the minimum element in the heap.
3. If its priority is higher:
   - Remove the minimum element.
   - Insert the new notification.
4. Otherwise ignore it.

This keeps the Top 10 notifications updated efficiently without reprocessing all notifications.

---

## Why Min Heap?

Using a Min Heap provides:

- Fast updates
- Low memory usage
- Efficient Top-K maintenance
- Better performance than sorting after every insertion
