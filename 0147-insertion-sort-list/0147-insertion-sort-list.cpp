/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* insertionSortList(ListNode* head) {
        ListNode dummy(0);
        ListNode* current = head;

        while (current) {
            ListNode* nextNode = current->next;
            ListNode* insertionPoint = &dummy;

            while (insertionPoint->next && insertionPoint->next->val < current->val) {
                insertionPoint = insertionPoint->next;
            }

            current->next = insertionPoint->next;
            insertionPoint->next = current;
            current = nextNode;
        }

        return dummy.next;
    }
};